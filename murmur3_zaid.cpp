#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include "Participants.h"

namespace
{
    // Перемешивание одного 4-байтового блока.
    inline uint32_t Scramble(uint32_t k)
    {
        k *= 0xcc9e2d51;
        k = (k << 15) | (k >> 17);
        k *= 0x1b873593;
        return k;
    }

    uint32_t Murmur3_32(const uint8_t* key, size_t len, uint32_t seed)
    {
        uint32_t h = seed;
        uint32_t k;

        for (size_t i = len >> 2; i; i--)
        {
            memcpy(&k, key, sizeof(uint32_t));
            key += sizeof(uint32_t);
            h ^= Scramble(k);
            h = (h << 13) | (h >> 19);
            h = h * 5 + 0xe6546b64;
         }

        // Хвост: оставшиеся 1–3 байта (если длина не кратна 4).
        k = 0;
        for (size_t i = len & 3; i; i--)
        {
            k <<= 8;
            k |= key[i - 1];
        }

        h ^= Scramble(k);

        h ^= static_cast<uint32_t>(len);
        h ^= h >> 16;
        h *= 0x85ebca6b;
        h ^= h >> 13;
        h *= 0xc2b2ae35;
        h ^= h >> 16;
        return h;
    }
}

std::string murmur3_zaid(const std::string& data)
{
    // Обрабатываем всю строку по её длине data.size() 
    const uint32_t h = Murmur3_32(
        reinterpret_cast<const uint8_t*>(data.data()), data.size(), 0);

    char buf[9];
    std::snprintf(buf, sizeof buf, "%08x", h);  // 8 символов, строчные, ведущие нули
    return std::string(buf, 8);
}