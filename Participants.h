#pragma once
#include <string>

// Все алгоритмы принимают строку и возвращают hex-строку.
using Participant = std::string(*)(const std::string&);

// Библиотечная SHA-256 через Windows CNG.
std::string sha256_reference(const std::string& data);

// Алгоритмы участников.
std::string jenkins_lookup3_by_Andreev(const std::string& data);
std::string murmur3_zaid(const std::string& data);
// std::string crc32_by_Sadaev(const std::string& data);
// std::string fnv1a_by_Ermakov(const std::string& data);
// std::string djb2_by_Patrika(const std::string& data);
