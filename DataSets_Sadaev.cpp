#include "DataSetRegister.h"

#include <cstddef>
#include <random>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace
{
    // Одинаковое число строк позволяет сравнивать влияние их длины.
    constexpr std::size_t rowCount = 10000;
    constexpr char alphabet[] = "abcdefghijklmnopqrstuvwxyz0123456789";
    constexpr std::size_t alphabetSize = sizeof(alphabet) - 1;

    std::vector<std::string> makeDataSet(std::size_t length, unsigned int seed)
    {
        std::mt19937 generator(seed);
        std::vector<std::string> rows;
        std::unordered_set<std::string> seen;
        rows.reserve(rowCount);
        seen.reserve(rowCount);

        // Берём диапазон, кратный размеру алфавита, для равных шансов символов.
        constexpr auto limit = (std::mt19937::max)() / alphabetSize * alphabetSize;
        while (rows.size() < rowCount)
        {
            std::string row(length, ' ');
            for (char& ch : row)
            {
                auto value = generator();
                while (value >= limit)
                    value = generator();
                ch = alphabet[value % alphabetSize];
            }

            // Сохраняем уникальные строки в порядке генерации.
            if (seen.insert(row).second)
                rows.push_back(std::move(row));
        }
        return rows;
    }
}

std::vector<std::string> Data1_by_Sadaev()
{
    return makeDataSet(5, 42);
}

std::vector<std::string> Data2_by_Sadaev()
{
    return makeDataSet(30, 43);
}

std::vector<std::string> Data3_by_Sadaev()
{
    return makeDataSet(1000, 44);
}
