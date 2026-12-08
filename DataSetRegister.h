#pragma once

#include "HashTypes.h"
#include <stack>
#include <string>
#include <utility>

// Объявления генераторов: реализации находятся в DataSets_Фамилия.cpp.

// Андреев
// std::vector<Bytes> Data1_by_Andreev();
// std::vector<Bytes> Data2_by_Andreev();
// std::vector<Bytes> Data3_by_Andreev();

inline std::stack<DataSet> GenerateDataSets()
{
    std::stack<DataSet> dataSets;

    // Сюда каждый участник добавляет ровно 3 строки регистрации.
    // В кавычках — уникальное понятное название; после запятой — генератор.
    // Пример: dataSets.push({"Andreev: 100000 short unique", Data1_by_Andreev()});

    //-------------------- Андреев --------------------
    // dataSets.push({"Andreev: set 1", Data1_by_Andreev()});
    // dataSets.push({"Andreev: set 2", Data2_by_Andreev()});
    // dataSets.push({"Andreev: set 3", Data3_by_Andreev()});

    if (dataSets.empty())
    {
        DataSet shortStrings;
        shortStrings.description = "DEMO: short unique (250000)";
        for (int i = 0; i < 250000; i++)
            shortStrings.data.push_back(TextBytes("key_" + std::to_string(i)));
        dataSets.push(std::move(shortStrings));

        DataSet longStrings;
        longStrings.description = "DEMO: long unique (250000)";
        for (int i = 0; i < 250000; i++)
            longStrings.data.push_back(TextBytes(std::string(100, 'a') + std::to_string(i)));
        dataSets.push(std::move(longStrings));

        DataSet repeatedStrings;
        repeatedStrings.description = "DEMO: repeated (100000, 1000 unique)";
        for (int i = 0; i < 100000; i++)
            repeatedStrings.data.push_back(TextBytes("value_" + std::to_string(i % 1000)));
        dataSets.push(std::move(repeatedStrings));
    }

    return dataSets;
}
