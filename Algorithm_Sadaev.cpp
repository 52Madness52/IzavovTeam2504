#include "Participants.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

std::string crc32_by_Sadaev(const std::string& data)
{
    // Таблица для отражённого полинома CRC-32/ISO-HDLC строится один раз.
    static const std::array<std::uint32_t, 256> table = [] {
        std::array<std::uint32_t, 256> values{};
        for (std::uint32_t i = 0; i < 256; ++i)
        {
            std::uint32_t value = i;
            for (int bit = 0; bit < 8; ++bit)
            {
                value = (value >> 1) ^ ((value & 1u) ? 0xEDB88320u : 0u);
            }
            values[i] = value;
        }
        return values;
    }();

    std::uint32_t crc = 0xFFFFFFFFu;
    for (std::size_t i = 0; i < data.size(); ++i)
    {
        const auto byte = static_cast<unsigned char>(data[i]);
        crc = (crc >> 8) ^ table[(crc ^ byte) & 0xFFu];
    }
    crc ^= 0xFFFFFFFFu;

    // Формат HashRace — ровно восемь цифр с ведущими нулями.
    static const char hex[] = "0123456789abcdef";
    std::string result(8, '0');
    for (std::size_t i = result.size(); i > 0; --i)
    {
        result[i - 1] = hex[crc & 0xFu];
        crc >>= 4;
    }
    return result;
}
