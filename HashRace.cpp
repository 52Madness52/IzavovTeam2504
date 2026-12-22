#include <vector>
#include <chrono>
#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <set>
#include <iomanip>
#include <algorithm>

#include "DataSetRegister.h"
#include "Participants.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace std;

#define RUN(x) { Run(#x, x, data); }

struct Result
{
    string algorithm;
    long long timeUs;
    size_t collisions;
    size_t uniqueInputs;
};

struct ReportRow
{
    string dataset;
    size_t elements;
    vector<Result> results;
};

static vector<Result> currentResults;
static vector<ReportRow> report;
static vector<string> csvLogs;
static string dataset;

// Короткие названия для компактной таблицы
string ShortName(const string& name)
{
    if (name == "sha256_reference") return "SHA-256";
    if (name == "murmur3_zaid") return "Murmur3";
    if (name == "jenkins_lookup3_by_Andreev") return "Jenkins Lookup3";
    if (name == "crc32_by_Sadaev") return "CRC-32";
    if (name == "fnv1a_by_Ermakov") return "FNV-1a";
    if (name == "djb2_by_Patrika") return "DJB2";
    return name;
}

// Запуск алгоритма, измерение времени и подсчёт коллизий
void Run(const string& method_name, Participant p, const vector<string>& data)
{
    vector<string> hashes;
    hashes.reserve(data.size());

    auto start = chrono::steady_clock::now();
    for (const string& element : data)
        hashes.push_back(p(element));
    auto stop = chrono::steady_clock::now();

    auto timeUs = chrono::duration_cast<chrono::microseconds>(stop - start).count();

    // Повтор одинаковой входной строки не является коллизией
    set<string> uniqueInputs;
    set<string> uniqueHashes;
    size_t collisions = 0;

    for (size_t i = 0; i < data.size(); i++)
    {
        if (uniqueInputs.insert(data[i]).second)
        {
            if (!uniqueHashes.insert(hashes[i]).second)
                collisions++;
        }
    }

    size_t uniqueCount = uniqueInputs.size();
    size_t hashBits = hashes.empty() ? 0 : hashes.front().size() * 4;
    double collisionRate = uniqueCount == 0 ? 0.0
        : 100.0 * collisions / uniqueCount;

    currentResults.push_back({ ShortName(method_name), timeUs, collisions, uniqueCount });

    // Подробная таблица для Excel остаётся в release.csv
    ostringstream csv;
    csv << '"' << dataset << '"' << ';'
        << data.size() << ';'
        << uniqueCount << ';'
        << method_name << ';'
        << hashBits << ';'
        << timeUs << ';'
        << fixed << setprecision(3) << timeUs / 1000.0 << ';'
        << collisions << ';'
        << fixed << setprecision(6) << collisionRate;
    csvLogs.push_back(csv.str());
}

// Одна строка = один набор, столбцы = алгоритмы
void PrintTable(ofstream& file, bool showCollisions)
{
    file << (showCollisions ? "COLLISIONS (count)\n" : "TIME (ms)\n");

    size_t datasetWidth = 24;
    for (const ReportRow& row : report)
        datasetWidth = max(datasetWidth, row.dataset.size() + 2);

    vector<size_t> widths;
    for (const Result& r : report.front().results)
        widths.push_back(max(size_t(12), r.algorithm.size() + 2));

    file << left << setw(static_cast<int>(datasetWidth)) << "Dataset"
        << right << setw(10) << "Count" << setw(10) << "Unique";

    for (size_t i = 0; i < widths.size(); i++)
        file << right << setw(static_cast<int>(widths[i]))
        << report.front().results[i].algorithm;
    file << '\n';

    size_t totalWidth = datasetWidth + 20;
    for (size_t width : widths)
        totalWidth += width;
    file << string(totalWidth, '-') << '\n';

    for (const ReportRow& row : report)
    {
        file << left << setw(static_cast<int>(datasetWidth)) << row.dataset
            << right << setw(10) << row.elements
            << setw(10) << row.results.front().uniqueInputs;

        for (size_t i = 0; i < row.results.size(); i++)
        {
            if (showCollisions)
                file << right << setw(static_cast<int>(widths[i])) << row.results[i].collisions;
            else
                file << right << setw(static_cast<int>(widths[i]))
                << fixed << setprecision(3) << row.results[i].timeUs / 1000.0;
        }
        file << '\n';
    }
    file << '\n';
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    cout << endl << "************** HASH RACE **************" << endl << endl;

    auto dataSets = GenerateDataSets();
    if (dataSets.empty())
    {
        cerr << "No data sets registered in DataSetRegister.h" << endl;
        return 1;
    }

    while (!dataSets.empty())
    {
        auto& ds = dataSets.top();
        dataset = ds.description;
        auto& data = ds.data;
        currentResults.clear();

        cout << "Testing: " << dataset << endl;

        //-------------------- Библиотечная SHA-256 (Windows CNG) --------------------
        RUN(sha256_reference);

        //-------------------- IzavovTeam --------------------
        RUN(murmur3_zaid);
        RUN(jenkins_lookup3_by_Andreev);
        RUN(crc32_by_Sadaev);
        RUN(fnv1a_by_Ermakov);
        // RUN(djb2_by_Patrika);

        report.push_back({ dataset, data.size(), currentResults });
        dataSets.pop();
    }

    ofstream fout("release.txt");
    if (!fout.is_open())
    {
        cerr << "Cannot open release.txt" << endl;
        return 1;
    }

    fout << "HASH RACE - RESULTS\n"
        << "One row per dataset. Time is total hashing time in milliseconds.\n\n";
    PrintTable(fout, false);
    PrintTable(fout, true);
    fout.close();

    ofstream csvFile("release.csv");
    if (!csvFile.is_open())
    {
        cerr << "Cannot open release.csv" << endl;
        return 1;
    }

    csvFile << "Dataset;Elements;UniqueInputs;Algorithm;HashBits;Time_us;Time_ms;Collisions;CollisionRate_pct\n";
    for (const string& line : csvLogs)
        csvFile << line << '\n';
    csvFile.close();

    cout << endl << "Testing finished!" << endl;
    cout << "Results saved to release.txt and release.csv" << endl;
    return 0;
}
