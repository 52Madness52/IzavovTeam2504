
#pragma once

#include <string>

// Общий тип функции хеширования
using Participant = std::string(*)(const std::string&);

//-------------------- Эталонные алгоритмы --------------------
std::string md5_reference(const std::string& data);
std::string sha256_reference(const std::string& data);

//-------------------- IzavovTeam --------------------

// Андреев - Jensen Lookup
std::string jensen_by_Andreev(const std::string& data);

// Зайд - MurmurHash3 x86_32
std::string murmur3_zaid(const std::string& data);
