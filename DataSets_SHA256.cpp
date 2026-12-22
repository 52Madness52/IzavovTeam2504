#include "DataSetRegister.h"
#include <random>
#include <unordered_set>

namespace
{
    const char ALPHABET[] = "0123456789abcdefghijklmnopqrstuvwxyz";

    // Число переводится в digits символов системы счисления с основанием 36.
    std::string Number36(int number, int digits)
    {
        std::string result(digits, '0');
        for (int i = digits - 1; i >= 0; i--)
        {
            result[i] = ALPHABET[number % 36];
            number /= 36;
        }
        return result;
    }

    // Все строки уникальны, различаются только символами в конце.
    std::vector<std::string> SimilarStrings(int count, int length, int digits)
    {
        std::vector<std::string> data;
        data.reserve(count);

        for (int i = 0; i < count; i++)
        {
            std::string text(length, 'a');
            text.replace(length - digits, digits, Number36(i, digits));
            data.push_back(text);
        }
        return data;
    }

    // Обычные псевдослучайные строки, одинаковые при каждом запуске.
    std::vector<std::string> RandomStrings(int count, int length)
    {
        std::mt19937 rng(2026);
        std::unordered_set<std::string> seen;
        seen.reserve(count * 2);

        std::vector<std::string> data;
        data.reserve(count);

        while (static_cast<int>(data.size()) < count)
        {
            std::string text(length, 'a');
            for (int i = 0; i < length; i++)
                text[i] = ALPHABET[rng() % 36];

            if (seen.insert(text).second)
                data.push_back(text);
        }
        return data;
    }
}

// Набор 1: выгодный для демонстрации коллизионной стойкости SHA-256.
// 500000 разных коротких строк, похожих друг на друга, по 5 символов.
// Для 32-битных алгоритмов возможны случайные коллизии; не гарантируются.
std::vector<std::string> Data1_SHA256()
{
    return SimilarStrings(500000, 5, 4);
}

// Набор 2: обычная нагрузка.
// 50000 уникальных случайных строк по 30 символов.
std::vector<std::string> Data2_SHA256()
{
    return RandomStrings(50000, 30);
}

// Набор 3: проверка затрат времени на длинных строках.
// 50000 уникальных строк по 1000 символов, почти весь текст повторяется.
// Это показывает вычислительную нагрузку, а не криптографическую уязвимость.
std::vector<std::string> Data3_SHA256()
{
    return SimilarStrings(50000, 1000, 5);
}
