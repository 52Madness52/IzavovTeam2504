#include "DataSetRegister.h"
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

namespace
{
    constexpr std::size_t count = 10000;
    constexpr char alphabet[] = "abcdefghijklmnopqrstuvwxyz0123456789";

    const auto generateSet = [](std::size_t length, unsigned seed)
    {
        std::mt19937 randomEngine(seed);
        std::vector<std::string> data;
        std::unordered_set<std::string> seen;
        data.reserve(count);
        seen.reserve(count);

        constexpr auto alphabetSize = sizeof(alphabet) - 1;
        constexpr auto limit = (std::mt19937::max)() / alphabetSize * alphabetSize;
        while (data.size() < count)
        {
            std::string line(length, ' ');
            for (char& symbol : line)
            {
                auto value = randomEngine();
                while (value >= limit)
                    value = randomEngine();
                symbol = alphabet[value % alphabetSize];
            }
            if (seen.insert(line).second)
                data.push_back(line);
        }
        return data;
    };
}

std::vector<std::string> Data1_by_Ermakov()
{
    return generateSet(5, 101u);
}

std::vector<std::string> Data2_by_Ermakov()
{
    return generateSet(30, 102u);
}

std::vector<std::string> Data3_by_Ermakov()
{
    return generateSet(1000, 103u);
}
