#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>
#include <random>
#include "DataSetRegister.h"

namespace
{
    // Параметры наборов
    const size_t COUNT      = 50000;  // строк в каждом наборе
    const size_t LEN_SHORT  = 5;      // набор 1: короткие строки
    const size_t LEN_MEDIUM = 30;     // набор 2: строки средней длины
    const size_t LEN_LONG   = 1000;   // набор 3: длинные строки
    const unsigned SEED     = 12345;  // начальное значение генератора

    const char ALPHABET[] = "abcdefghijklmnopqrstuvwxyz0123456789";
    const size_t ALPHABET_SIZE = sizeof(ALPHABET) - 1;

    std::vector<std::string> Generate(size_t length, unsigned seed)
    {
        if (length < 20 && std::pow(static_cast<double>(ALPHABET_SIZE), static_cast<double>(length)) < static_cast<double>(COUNT))
            throw std::runtime_error("Слишком короткие строки для такого количества уникальных значений");

        std::mt19937 rng(seed);
        std::unordered_set<std::string> seen;
        seen.reserve(COUNT * 2);

        std::vector<std::string> data;
        data.reserve(COUNT);

        while (data.size() < COUNT)
        {
            std::string s(length, ' ');
            for (size_t i = 0; i < length; ++i)
                s[i] = ALPHABET[rng() % ALPHABET_SIZE];

            if (seen.insert(s).second)  // добавляем только новые строки
                data.push_back(std::move(s));
        }
        return data;
    }
}

std::vector<std::string> Data1_zaid()
{
    return Generate(LEN_SHORT, SEED);
}

std::vector<std::string> Data2_zaid()
{
    return Generate(LEN_MEDIUM, SEED + 1);
}

std::vector<std::string> Data3_zaid()
{
    return Generate(LEN_LONG, SEED + 2);
}