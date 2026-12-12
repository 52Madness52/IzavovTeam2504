
#pragma once

#include <stack>
#include <string>
#include <vector>

// Описание одного набора данных
struct DataSet
{
    std::string description;
    std::vector<std::string> data;
};

//-------------------- Андреев --------------------
std::vector<std::string> Data1_by_Andreev();
std::vector<std::string> Data2_by_Andreev();
std::vector<std::string> Data3_by_Andreev();

// Регистрация всех наборов данных
inline std::stack<DataSet> GenerateDataSets()
{
    std::stack<DataSet> dataSets;

    //-------------------- Андреев --------------------
    // dataSets.push({"Andreev: set 1", Data1_by_Andreev()});
    // dataSets.push({"Andreev: set 2", Data2_by_Andreev()});
    // dataSets.push({"Andreev: set 3", Data3_by_Andreev()});

    return dataSets;
}
