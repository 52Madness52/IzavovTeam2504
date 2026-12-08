#include "HashTypes.h"

#include <windows.h>
#include <bcrypt.h>
#include <stdexcept>

#pragma comment(lib, "bcrypt.lib")

static Digest HashCNG(BCRYPT_ALG_HANDLE algorithm, const Bytes& data, ULONG hashSize)
{
    Digest result(hashSize);
    unsigned char empty = 0;

    PUCHAR input = data.empty()
        ? &empty
        : const_cast<PUCHAR>(data.data());

    NTSTATUS status = BCryptHash(
        algorithm,
        nullptr,
        0,
        input,
        static_cast<ULONG>(data.size()),
        result.data(),
        hashSize
    );

    if (status < 0)
        throw std::runtime_error("BCryptHash failed");

    return result;
}

Digest md5_reference(const Bytes& data)
{
    return HashCNG(BCRYPT_MD5_ALG_HANDLE, data, 16);
}

Digest sha256_reference(const Bytes& data)
{
    return HashCNG(BCRYPT_SHA256_ALG_HANDLE, data, 32);
}
