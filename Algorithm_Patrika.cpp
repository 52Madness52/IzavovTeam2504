#include "Participants.h"
#include <string>
#include <cstdint>
#include <iomanip>
#include <sstream>

std::string djb2_by_Patrika(const std::string& data)
{
    uint32_t hash = 5381;
    for (unsigned char c : data)
    {
        hash = hash * 33u + c;
    }

    std::ostringstream oss;
    oss << std::hex << std::setw(8) << std::setfill('0') << hash;
    return oss.str();
}