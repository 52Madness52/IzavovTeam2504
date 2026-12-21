#include <cstdio>
#include <string>
#include <unordered_set>
#include <vector>

std::string murmur3_zaid(const std::string& data);
std::vector<std::string> Data1_zaid();
std::vector<std::string> Data2_zaid();
std::vector<std::string> Data3_zaid();

static int failed = 0;

static void Check(bool ok, const std::string& what)
{
    std::printf("%-5s %s\n", ok ? "OK" : "FAIL", what.c_str());
    if (!ok) ++failed;
}

static bool IsLowerHex(const std::string& s)
{
    for (char c : s)
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
    return true;
}

int main()
{
    // Алгоритм 
    std::printf("Алгоритм \n");
    struct { const char* in; const char* expected; } vectors[] = 
    {
        {"", "00000000"},
        {"test", "ba6bd213"},
        {"Hello, world!", "c0363e43"},
        {"The quick brown fox jumps over the lazy dog", "2e4ff723"},
    };

    for (auto& v : vectors)
    {
        std::string got = murmur3_zaid(v.in);
        Check(got == v.expected, std::string("\"") + v.in + "\" -> " + got + " (ожидалось " + v.expected + ")");
    }

    bool formatOk = true;
    
    for (int i = 0; i < 1000; ++i)
    {
        std::string h = murmur3_zaid("key" + std::to_string(i));
        if (h.size() != 8 || !IsLowerHex(h)) formatOk = false;
    }
    Check(formatOk, "формат: ровно 8 символов, строчные hex, без 0x");
    Check(murmur3_zaid("abc") == murmur3_zaid("abc"), "один и тот же вход -> один и тот же хеш");

    // Наборы данных 
    std::printf("\n== Наборы данных ==\n");
    const char* alphabet = "abcdefghijklmnopqrstuvwxyz0123456789";
    std::vector<std::string> sets[3] = {Data1_zaid(), Data2_zaid(), Data3_zaid()};
    std::vector<std::string> again[3] = {Data1_zaid(), Data2_zaid(), Data3_zaid()};

    for (int i = 0; i < 3; ++i)
    {
        const auto& d = sets[i];
        std::string name = "набор " + std::to_string(i + 1);
        Check(!d.empty(), name + ": не пустой, строк: " + std::to_string(d.size()));
        if (d.empty()) continue;

        size_t len = d[0].size();
        bool sameLen = true, alphaOk = true;
        std::unordered_set<std::string> uniq(d.begin(), d.end());

        for (const auto& s : d)
        {
            if (s.size() != len) sameLen = false;
            if (s.find_first_not_of(alphabet) != std::string::npos) alphaOk = false;
        }
        Check(sameLen, name + ": длина всех строк одинакова = " + std::to_string(len));
        Check(alphaOk, name + ": только символы a–z и 0–9");
        Check(uniq.size() == d.size(), name + ": все строки уникальны (" + std::to_string(uniq.size()) + ")");
        Check(d == again[i], name + ": воспроизводим (повторный вызов даёт то же самое)");
        std::printf("      пример: %s\n", d[0].substr(0, 40).c_str());
    }
    Check(sets[0].size() == sets[1].size() && sets[1].size() == sets[2].size(),
          "во всех трёх наборах одинаковое количество строк");

    std::printf("\n%s\n", failed == 0 ? "Всё в порядке." : "Есть ошибки!");
    return failed == 0 ? 0 : 1;
}
