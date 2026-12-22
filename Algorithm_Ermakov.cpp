#include "Participants.h"
#include <cstdint>
#include <string>

std::string fnv1a_by_Ermakov(const std::string& data)
{
    std::uint32_t hash = 2166136261u;
    for (std::size_t i = 0; i < data.size(); ++i)
    {
        hash ^= static_cast<unsigned char>(data[i]);
        hash *= 16777619u;
    }

    constexpr char digits[] = "0123456789abcdef";
    std::string result(8, '0');
    for (std::size_t i = result.size(); i > 0; --i)
    {
        result[i - 1] = digits[hash & 15u];
        hash >>= 4;
    }
    return result;
}
