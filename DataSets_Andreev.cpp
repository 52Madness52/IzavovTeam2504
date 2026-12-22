#include "DataSetRegister.h"
#include <random>
#include <unordered_set>

namespace
{
    std::vector<std::string> generateStrings(std::size_t length)
    {
        const std::size_t count = 100000;
        const std::string alphabet = "abcdefghijklmnopqrstuvwxyz0123456789";
        std::mt19937 generator(2504);
        std::uniform_int_distribution<int> index(0, static_cast<int>(alphabet.size()) - 1);

        std::vector<std::string> data;
        std::unordered_set<std::string> seen;
        data.reserve(count);
        seen.reserve(count);

        std::string value(length, ' ');
        while (data.size() < count)
        {
            for (char& ch : value)
                ch = alphabet[index(generator)];

            if (seen.insert(value).second)
                data.push_back(value);
        }
        return data;
    }
}

std::vector<std::string> Data1_by_Andreev()
{
    return generateStrings(5);
}

std::vector<std::string> Data2_by_Andreev()
{
    return generateStrings(30);
}

std::vector<std::string> Data3_by_Andreev()
{
    return generateStrings(1000);
}
