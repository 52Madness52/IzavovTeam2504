#include "DataSetRegister.h"
#include <string>
#include <vector>

// 5 chars
std::vector<std::string> Data1_by_Patrika()
{
    std::vector<std::string> data;
    for (int i = 0; i < 10000; ++i)
    {
        std::string s = std::to_string(10000 + i).substr(1);
        s = "P" + s;
        data.push_back(s);
    }
    return data;
}

// 30 chars
std::vector<std::string> Data2_by_Patrika()
{
    std::vector<std::string> data;
    const std::string prefix = "Patrika_";
    for (int i = 0; i < 10000; ++i)
    {
        std::string s = prefix + std::to_string(i);
        while (s.size() < 30) s.push_back('x');
        data.push_back(s);
    }
    return data;
}

// 1000 chars
std::vector<std::string> Data3_by_Patrika()
{
    std::vector<std::string> data;
    for (int i = 0; i < 10000; ++i)
    {
        std::string s = "P_" + std::to_string(i) + "_";
        while (s.size() < 1000) s.push_back('z');
        data.push_back(s);
    }
    return data;
}