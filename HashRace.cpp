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

// Запуск алгоритма и измерение времени
void Run(const string& method_name, Participant p, const vector<string>& data)
{
    vector<string> res;
    res.reserve(data.size());

    auto start = chrono::steady_clock::now();

    for (const string& element : data)
        res.push_back(p(element));

    auto stop = chrono::steady_clock::now();

    auto time = chrono::duration_cast<chrono::microseconds>(
        stop - start
    ).count();


    // Проверяем коллизии
    set<string> uniqueInputs;
    set<string> uniqueHashes;

    size_t collisions = 0;

    for (size_t i = 0; i < data.size(); i++)
    {
        if (uniqueInputs.insert(data[i]).second)
        {
            if (!uniqueHashes.insert(res[i]).second)
                collisions++;
        }
    }

    // Вычисляем количество уникальных входных данных
    size_t uniqueCount = uniqueInputs.size();

    // Определяем размер хеша в битах
    // Все алгоритмы возвращают шестнадцатеричную строку
    size_t hashBits = res.empty() ? 0 : res.front().size() * 4;

    double collisionRate = uniqueCount == 0
        ? 0.0
        : 100.0 * collisions / uniqueCount;


    // Формируем строку результата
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

    cout << endl << "************** HASH RACE **************" << endl << endl;

    // Получаем все зарегистрированные наборы данных
    auto dataSets = GenerateDataSets();

    while (!dataSets.empty())
    {
        auto& ds = dataSets.top();

        dataset = ds.description;
        auto& data = ds.data;

        cout << "Testing: " << dataset << endl;

        team = "WindowsCNG";

        RUN(md5_reference);
        RUN(sha256_reference);

        //-------------------- IzavovTeam --------------------
        team = "IzavovTeam";
        
        RUN(murmur3_zaid);

        dataSets.pop();
    }

    //-------------------- Сохранение результатов --------------------
    ofstream fout("release.txt");

    if (!fout.is_open())
    {
        cerr << "Cannot open release.txt" << endl;
        return 1;
    }

    fout << "Dataset\tElements\tUniqueInputs\tTeam\tAlgorithm\tHashBits\tTime_us\tCollisions\tCollisionRate_pct\n";

    for (const string& s : logs)
        fout << s << endl;

    fout.close();

    cout << endl << "Testing finished!" << endl;
    cout << "Results saved to release.txt" << endl;

    return 0;
}
