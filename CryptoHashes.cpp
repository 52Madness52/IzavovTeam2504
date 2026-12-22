#include <windows.h>
#include <bcrypt.h>

#include <string>
#include <vector>
#include <stdexcept>

#pragma comment(lib, "bcrypt.lib")

// Используем встроенную реализацию SHA-256 из Windows CNG.
// Результат возвращаем как шестнадцатеричную строку.
static std::string HashCNG(
    BCRYPT_ALG_HANDLE algorithm,
    const std::string& data,
    ULONG hashSize)
{
    std::vector<unsigned char> hashBytes(hashSize);
    unsigned char empty = 0;

    PUCHAR input = data.empty()
        ? &empty
        : reinterpret_cast<PUCHAR>(const_cast<char*>(data.data()));

    NTSTATUS status = BCryptHash(
        algorithm,
        nullptr,
        0,
        input,
        static_cast<ULONG>(data.size()),
        hashBytes.data(),
        hashSize
    );

    if (status < 0)
        throw std::runtime_error("BCryptHash failed");

    const char hex[] = "0123456789abcdef";
    std::string result;
    result.reserve(hashSize * 2);

    for (unsigned char byte : hashBytes)
    {
        result.push_back(hex[byte >> 4]);
        result.push_back(hex[byte & 0x0F]);
    }

    return result;
}

std::string sha256_reference(const std::string& data)
{
    return HashCNG(BCRYPT_SHA256_ALG_HANDLE, data, 32);
}
