#pragma once
#include <stack>
#include <string>
#include <vector>

struct DataSet
{
    std::string description;
    std::vector<std::string> data;
};

// Jenkins lookup3:
std::vector<std::string> Data1_by_Andreev();
std::vector<std::string> Data2_by_Andreev();
std::vector<std::string> Data3_by_Andreev();

// murmur:
std::vector<std::string> Data1_zaid();
std::vector<std::string> Data2_zaid();
std::vector<std::string> Data3_zaid();

// SHA-256:
std::vector<std::string> Data1_SHA256();
std::vector<std::string> Data2_SHA256();
std::vector<std::string> Data3_SHA256();

std::vector<std::string> Data1_by_Ermakov();
std::vector<std::string> Data2_by_Ermakov();
std::vector<std::string> Data3_by_Ermakov();

// CRC-32/ISO-HDLC:
std::vector<std::string> Data1_by_Sadaev();
std::vector<std::string> Data2_by_Sadaev();
std::vector<std::string> Data3_by_Sadaev();

// DJB2:
std::vector<std::string> Data1_by_Patrika();
std::vector<std::string> Data2_by_Patrika();
std::vector<std::string> Data3_by_Patrika();

inline std::stack<DataSet> GenerateDataSets()
{
    std::stack<DataSet> dataSets;

    // murmur:
    dataSets.push({ "Zaid: 5 chars", Data1_zaid() });
    dataSets.push({ "Zaid: 30 chars", Data2_zaid() });
    dataSets.push({ "Zaid: 1000 chars", Data3_zaid() });

    // SHA-256:
    dataSets.push({ "Izavov: 5 chars", Data1_SHA256() });
    dataSets.push({ "Izavov: 30 chars", Data2_SHA256() });
    dataSets.push({ "Izavov: 1000 chars", Data3_SHA256() });

    // fnv1a:
    dataSets.push({ "Ermakov: 5 chars", Data1_by_Ermakov() });
    dataSets.push({ "Ermakov: 30 chars", Data2_by_Ermakov() });
    dataSets.push({ "Ermakov: 1000 chars", Data3_by_Ermakov() });

    // CRC-32/ISO-HDLC:
    dataSets.push({ "Sadaev: 5 chars", Data1_by_Sadaev() });
    dataSets.push({ "Sadaev: 30 chars", Data2_by_Sadaev() });
    dataSets.push({ "Sadaev: 1000 chars", Data3_by_Sadaev() });

    // Jenkins lookup3:
    dataSets.push({ "Andreev: 5 chars", Data1_by_Andreev() });
    dataSets.push({ "Andreev: 30 chars", Data2_by_Andreev() });
    dataSets.push({ "Andreev: 1000 chars", Data3_by_Andreev() });

    // DJB2:
    dataSets.push({ "Patrika: 5 chars", Data1_by_Patrika() });
    dataSets.push({ "Patrika: 30 chars", Data2_by_Patrika() });
    dataSets.push({ "Patrika: 1000 chars", Data3_by_Patrika() });

    return dataSets;
}
