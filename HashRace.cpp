#include <vector>
#include <chrono>
#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <set>
#include <iomanip>

#include "DataSetRegister.h"
#include "Participants.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

#define RUN(x) {               \
    Run(#x, x, data);          \
}

static string team = "";
static string dataset = "";
static vector<string> logs;

// Измеряем время отдельно от подсчета коллизий.
void Run(string method_name, Participant p, const vector<Bytes>& data)
{
    vector<Digest> res;
    res.reserve(data.size());

    auto start = chrono::steady_clock::now();

    for (const Bytes& element : data)
        res.push_back(p(element));

    auto stop = chrono::steady_clock::now();

    auto time = chrono::duration_cast<chrono::microseconds>(stop - start).count();

    // Одинаковый вход, повторяющийся несколько раз, не является коллизией.
    // Коллизии считаются только между разными входными значениями.
    set<Bytes> uniqueInputs;
    set<Digest> uniqueHashes;
    size_t collisions = 0;

    for (size_t i = 0; i < data.size(); i++)
    {
        if (uniqueInputs.insert(data[i]).second)
        {
            if (!uniqueHashes.insert(res[i]).second)
                collisions++;
        }
    }

    size_t uniqueCount = uniqueInputs.size();
    size_t hashBits = res.empty() ? 0 : res.front().size() * 8;
    double collisionRate = uniqueCount == 0
        ? 0.0
        : 100.0 * collisions / uniqueCount;

    ostringstream oss;
    oss << "\"" << dataset << "\"\t"
        << data.size() << "\t"
        << uniqueCount << "\t"
        << team << "\t"
        << method_name << "\t"
        << hashBits << "\t"
        << time << "\t"
        << collisions << "\t"
        << fixed << setprecision(6) << collisionRate;

    logs.push_back(oss.str());
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    cout << endl << "**************HASH RACE**************" << endl << endl;
    auto dataSets = GenerateDataSets();

    while (!dataSets.empty())
    {
        auto& ds = dataSets.top();
        dataset = ds.description;
        auto& data = ds.data;

        cout << "Testing: " << dataset << endl;

        //-------------------- Эталонные алгоритмы --------------------
        team = "WindowsCNG";
        RUN(md5_reference);
        RUN(sha256_reference);

        //-------------------- IzavovTeam --------------------
        team = "IzavovTeam";
        // Подключайте только реально реализованные функции.
        // RUN(jensen_by_Andreev);
        // RUN(murmur3_by_Zayats);
        // RUN(crc32_by_Sadaev);
        // RUN(fnv1a_by_Ermakov);
        // RUN(djb2_by_Patrika);

        dataSets.pop();
    }

    ofstream fout("release.txt");
    if (!fout.is_open())
    {
        cerr << "Cannot open release.txt" << endl;
        return 1;
    }

    fout << "Dataset\tElements\tUniqueInputs\tTeam\tAlgorithm\tHashBits\tTime_us\tCollisions\tCollisionRate_pct\n";
    for (const string& s : logs)
        fout << s << endl;

    cout << "Testing finished!" << endl;
    return 0;
}
