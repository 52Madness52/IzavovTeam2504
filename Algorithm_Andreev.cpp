// Владимир Андреев. Jenkins lookup3, вариант hashlittle с начальным параметром 0.
// Оригинал Боба Дженкинса: https://burtleburtle.net/bob/c/lookup3.c
#include "Participants.h"
#include <cstdint>

namespace
{
    using std::uint32_t;

    // Биты, вышедшие слева, возвращаются справа.
    uint32_t rotateLeft(uint32_t value, int shift)
    {
        return (value << shift) | (value >> (32 - shift));
    }

    // Собираем число из следующих четырёх байтов, начиная с младшего.
    // В конце строки недостающие байты считаем нулевыми.
    uint32_t readWord(const std::string& data, std::size_t& pos)
    {
        uint32_t word = 0;
        for (int i = 0; i < 4 && pos < data.size(); ++i)
        {
            uint32_t byte = static_cast<unsigned char>(data[pos]);
            word |= byte << (8 * i);
            ++pos;
        }
        return word;
    }

    // Шесть шагов перемешивания из lookup3. Переполнение uint32_t намеренное.
    void mix(uint32_t& a, uint32_t& b, uint32_t& c)
    {
        a -= c; a ^= rotateLeft(c, 4);  c += b;
        b -= a; b ^= rotateLeft(a, 6);  a += c;
        c -= b; c ^= rotateLeft(b, 8);  b += a;
        a -= c; a ^= rotateLeft(c, 16); c += b;
        b -= a; b ^= rotateLeft(a, 19); a += c;
        c -= b; c ^= rotateLeft(b, 4);  b += a;
    }

    // После последнего блока результат остаётся в c.
    uint32_t finish(uint32_t a, uint32_t b, uint32_t c)
    {
        c ^= b; c -= rotateLeft(b, 14);
        a ^= c; a -= rotateLeft(c, 11);
        b ^= a; b -= rotateLeft(a, 25);
        c ^= b; c -= rotateLeft(b, 16);
        a ^= c; a -= rotateLeft(c, 4);
        b ^= a; b -= rotateLeft(a, 14);
        c ^= b; c -= rotateLeft(b, 24);
        return c;
    }

    std::string toHex(uint32_t value)
    {
        const char digits[] = "0123456789abcdef";
        std::string result(8, '0');
        for (int i = 7; i >= 0; --i)
        {
            result[i] = digits[value & 15];
            value >>= 4;
        }
        return result;
    }
}

std::string jenkins_lookup3_by_Andreev(const std::string& data)
{
    uint32_t a = 0xdeadbeefu + static_cast<uint32_t>(data.size());
    uint32_t b = a;
    uint32_t c = a;

    std::size_t pos = 0;
    while (pos < data.size())
    {
        // Один блок содержит до 12 байтов (три числа по 4 байта).
        a += readWord(data, pos);
        b += readWord(data, pos);
        c += readWord(data, pos);

        if (pos == data.size())
            c = finish(a, b, c);
        else
            mix(a, b, c);
    }

    // Для пустой строки цикл пропускается, получаем "deadbeef".
    return toHex(c);
}
