#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <optional>
#include <cstdint>
#include <cstddef>
#include <chrono>
#include <fstream>
#include <random>
#include <algorithm>
#include <cassert>
#include <limits>
#include <stdexcept>
#include <cstdlib>

// ============================================================
//  Счётчик операций
// ============================================================

struct OpCounter {
    std::uint64_t comparisons = 0;
    void reset() { comparisons = 0; }
};

// ============================================================
//  Наивный алгоритм O(n^2)
// ============================================================

std::optional<long long> majorityNaive(
    const std::vector<long long>& a,
    OpCounter* counter = nullptr
) {
    const std::size_t n = a.size();
    if (n == 0) return std::nullopt;

    for (std::size_t i = 0; i < n; ++i) {
        std::size_t count = 0;
        for (std::size_t j = 0; j < n; ++j) {
            if (counter) ++counter->comparisons;
            if (a[i] == a[j]) ++count;
        }
        if (count > n / 2) return a[i];
    }
    return std::nullopt;
}

// ============================================================
//  Алгоритм Бойера–Мура O(n)
// ============================================================

std::optional<long long> majorityBoyerMoore(
    const std::vector<long long>& a,
    OpCounter* counter = nullptr
) {
    const std::size_t n = a.size();
    if (n == 0) return std::nullopt;

    long long candidate = a[0];
    std::size_t balance = 1;

    for (std::size_t i = 1; i < n; ++i) {
        if (balance == 0) {
            candidate = a[i];
            balance = 1;
        } else {
            if (counter) ++counter->comparisons;
            if (a[i] == candidate) ++balance;
            else --balance;
        }
    }

    std::size_t count = 0;
    for (std::size_t i = 0; i < n; ++i) {
        if (counter) ++counter->comparisons;
        if (a[i] == candidate) ++count;
    }

    if (count > n / 2) return candidate;
    return std::nullopt;
}

// ============================================================
//  Ввод-вывод
// ============================================================

std::vector<long long> readArray(std::istream& in) {
    std::size_t n = 0;
    if (!(in >> n)) return {};
    std::vector<long long> a(n);
    for (std::size_t i = 0; i < n; ++i) in >> a[i];
    return a;
}

void printResult(const std::optional<long long>& res, std::ostream& out) {
    if (res.has_value()) out << *res << '\n';
    else out << "NO_MAJORITY\n";
}

// ============================================================
//  Генерация данных для бенчмарка
// ============================================================

std::vector<long long> generateMajorityAtEnd(std::size_t n) {
    std::vector<long long> a(n);
    if (n == 0) return a;

    const std::size_t majorityCount = n / 2 + 1;
    const std::size_t otherCount = n - majorityCount;

    for (std::size_t i = 0; i < otherCount; ++i)
        a[i] = 1000000LL + static_cast<long long>(i);
    for (std::size_t i = otherCount; i < n; ++i)
        a[i] = 42LL;

    return a;
}

// ============================================================
//  Тесты (пункт 5 — расширенная версия)
// ============================================================

static void checkCase(
    const std::string& name,
    const std::vector<long long>& a,
    const std::optional<long long>& expected
) {
    OpCounter cNaive, cBm;

    auto rNaive = majorityNaive(a, &cNaive);
    auto rBm    = majorityBoyerMoore(a, &cBm);

    if (rNaive != rBm) {
        std::cerr << "[FAIL] " << name
                  << ": naive=" << (rNaive ? std::to_string(*rNaive) : "nullopt")
                  << " bm="    << (rBm    ? std::to_string(*rBm)    : "nullopt")
                  << "\n";
        std::abort();
    }

    if (rNaive != expected) {
        std::cerr << "[FAIL] " << name
                  << ": expected=" << (expected ? std::to_string(*expected) : "nullopt")
                  << " got="      << (rNaive    ? std::to_string(*rNaive)    : "nullopt")
                  << "\n";
        std::abort();
    }

    if (!a.empty() && cNaive.comparisons < a.size()) {
        std::cerr << "[FAIL] " << name
                  << ": naive comparisons too small: " << cNaive.comparisons << "\n";
        std::abort();
    }
    if (!a.empty() && cBm.comparisons == 0) {
        std::cerr << "[FAIL] " << name
                  << ": bm comparisons == 0\n";
        std::abort();
    }
}

int runTests() {
    using ll = long long;
    const ll LL_MIN = std::numeric_limits<ll>::min();
    const ll LL_MAX = std::numeric_limits<ll>::max();

    std::cout << "=== Running correctness tests ===\n";

    // ---------- 1. Пустой ввод ----------
    checkCase("empty", {}, std::nullopt);

    // ---------- 2. Один элемент ----------
    checkCase("single_zero",   {0},   0);
    checkCase("single_pos",    {5},   5);
    checkCase("single_neg",    {-7},  -7);
    checkCase("single_min",    {LL_MIN}, LL_MIN);
    checkCase("single_max",    {LL_MAX}, LL_MAX);

    // ---------- 3. Два элемента ----------
    checkCase("two_same",      {1, 1},   1);
    checkCase("two_diff",      {1, 2},   std::nullopt);
    checkCase("two_min_max",   {LL_MIN, LL_MAX}, std::nullopt);
    checkCase("two_min_min",   {LL_MIN, LL_MIN}, LL_MIN);
    checkCase("two_max_max",   {LL_MAX, LL_MAX}, LL_MAX);

    // ---------- 4. Нет мажорантного элемента ----------
    checkCase("no_maj_3",      {1, 2, 3},       std::nullopt);
    checkCase("no_maj_4",      {1, 2, 3, 4},    std::nullopt);
    checkCase("no_maj_5",      {1, 1, 2, 2, 3}, std::nullopt);
    checkCase("no_maj_6",      {1, 1, 2, 2, 3, 3}, std::nullopt);

    // ---------- 5. Все элементы одинаковые ----------
    checkCase("all_same_3",    {7, 7, 7},       7);
    checkCase("all_same_4",    {7, 7, 7, 7},    7);
    checkCase("all_same_5",    {7, 7, 7, 7, 7}, 7);
    checkCase("all_same_min",  {LL_MIN, LL_MIN, LL_MIN, LL_MIN}, LL_MIN);
    checkCase("all_same_max",  {LL_MAX, LL_MAX, LL_MAX, LL_MAX}, LL_MAX);

    // ---------- 6. Мажорантный элемент в начале / середине / конце ----------
    checkCase("maj_start_5",   {2, 2, 2, 1, 3},  2);
    checkCase("maj_middle_5",  {1, 2, 2, 2, 3},  2);
    checkCase("maj_end_5",     {1, 3, 2, 2, 2},  2);
    checkCase("maj_start_7",   {9, 9, 9, 9, 1, 2, 3}, 9);
    checkCase("maj_middle_7",  {1, 2, 9, 9, 9, 9, 3}, 9);
    checkCase("maj_end_7",     {1, 2, 3, 9, 9, 9, 9}, 9);

    // ---------- 7. Граница n/2: ровно половина — НЕ мажорант ----------
    checkCase("half_n4",       {1, 1, 2, 2},     std::nullopt);
    checkCase("half_n6",       {1, 1, 1, 2, 2, 2}, std::nullopt);
    checkCase("half_n8",       {5, 5, 5, 5, 1, 2, 3, 4}, std::nullopt);

    // ---------- 8. Граница n/2 + 1: строго больше половины — мажорант ----------
    checkCase("more_than_half_n4", {1, 1, 1, 2}, 1);
    checkCase("more_than_half_n6", {1, 1, 1, 1, 2, 3}, 1);
    checkCase("more_than_half_n8", {5, 5, 5, 5, 5, 1, 2, 3}, 5);

    // ---------- 9. Отрицательные значения ----------
    checkCase("neg_maj",       {-1, -1, -1, 2, 3}, -1);
    checkCase("neg_no_maj",    {-1, -2, -3, -4},   std::nullopt);
    checkCase("neg_and_pos",   {-5, -5, 5, 5, -5}, -5);

    // ---------- 10. Максимальные допустимые значения ----------
    checkCase("max_maj",       {LL_MAX, LL_MAX, LL_MAX, 0}, LL_MAX);
    checkCase("min_maj",       {LL_MIN, LL_MIN, LL_MIN, 0}, LL_MIN);
    checkCase("min_max_mix",   {LL_MIN, LL_MIN, LL_MAX, LL_MAX, LL_MIN}, LL_MIN);
    checkCase("max_no_maj",    {LL_MAX, 0, LL_MIN, 1}, std::nullopt);

    // ---------- 11. Чётная / нечётная длина ----------
    checkCase("odd_len_maj",   {4, 4, 4, 1, 2},  4);
    checkCase("even_len_maj",  {4, 4, 4, 4, 1, 2}, 4);   // исправлено
    checkCase("odd_len_no",    {1, 2, 3},        std::nullopt);
    checkCase("even_len_no",   {1, 2, 3, 4},     std::nullopt);

    // ---------- 12. Случайные массивы ----------
    std::mt19937 rng(12345);

    for (int t = 0; t < 200; ++t) {
        std::size_t n = rng() % 60;
        std::vector<ll> a(n);
        for (auto& x : a) x = static_cast<ll>(rng() % 7) - 3;

        OpCounter c1, c2;
        auto r1 = majorityNaive(a, &c1);
        auto r2 = majorityBoyerMoore(a, &c2);
        if (r1 != r2) {
            std::cerr << "[FAIL] random_no_guarantee #" << t << "\n";
            std::abort();
        }
    }

    for (int t = 0; t < 100; ++t) {
        std::size_t n = 1 + rng() % 80;
        std::vector<ll> a(n);
        for (auto& x : a) x = static_cast<ll>(rng() % 100);

        ll maj = 1000 + t;
        std::size_t need = n / 2 + 1;
        for (std::size_t i = 0; i < need; ++i) a[i] = maj;
        std::shuffle(a.begin(), a.end(), rng);

        OpCounter c1, c2;
        auto r1 = majorityNaive(a, &c1);
        auto r2 = majorityBoyerMoore(a, &c2);
        if (r1 != r2 || !r1.has_value() || *r1 != maj) {
            std::cerr << "[FAIL] random_with_guarantee #" << t << "\n";
            std::abort();
        }
    }

    // ---------- 13. Сравнение на больших массивах (n = 1000) ----------
    {
        std::vector<ll> a(1000);
        for (std::size_t i = 0; i < 1000; ++i)
            a[i] = (i < 501) ? 42 : static_cast<ll>(i);

        OpCounter c1, c2;
        auto r1 = majorityNaive(a, &c1);
        auto r2 = majorityBoyerMoore(a, &c2);
        if (r1 != r2 || !r1.has_value() || *r1 != 42) {
            std::cerr << "[FAIL] large_n1000\n";
            std::abort();
        }
    }

    // ---------- 14. Проверка, что наивный алгоритм делает больше сравнений ----------
    {
        std::vector<ll> a(200);
        for (std::size_t i = 0; i < 99; ++i) a[i] = static_cast<ll>(i);
        for (std::size_t i = 99; i < 200; ++i) a[i] = 42;   // 101 элемент == 42

        OpCounter c1, c2;
        auto r1 = majorityNaive(a, &c1);
        auto r2 = majorityBoyerMoore(a, &c2);

        if (r1 != r2 || !r1.has_value() || *r1 != 42) {
            std::cerr << "[FAIL] comparison_count_test\n";
            std::abort();
        }
        if (c1.comparisons <= c2.comparisons) {
            std::cerr << "[FAIL] expected naive > bm comparisons: "
                      << c1.comparisons << " vs " << c2.comparisons << "\n";
            std::abort();
        }
    }

    // ---------- 15. Проверка интерактивного ввода-вывода ----------
    {
        std::istringstream iss("5 1 2 1 1 1");
        auto a = readArray(iss);
        if (a.size() != 5 || a[0] != 1 || a[4] != 1) {
            std::cerr << "[FAIL] readArray basic\n";
            std::abort();
        }
    }
    {
        std::istringstream iss("");
        auto a = readArray(iss);
        if (!a.empty()) {
            std::cerr << "[FAIL] readArray empty\n";
            std::abort();
        }
    }
    {
        std::istringstream iss("abc");
        auto a = readArray(iss);
        if (!a.empty()) {
            std::cerr << "[FAIL] readArray invalid\n";
            std::abort();
        }
    }

    std::cout << "All tests passed\n";
    return 0;
}

// ============================================================
//  Замеры эффективности
// ============================================================

struct BenchmarkResult {
    std::size_t n;
    std::uint64_t naiveComparisons;
    std::uint64_t bmComparisons;
    double naiveMs;
    double bmMs;
    bool hasMajority;
};

std::vector<BenchmarkResult> runBenchmark(
    const std::vector<std::size_t>& sizes,
    const std::string& csvPath
) {
    std::vector<BenchmarkResult> results;
    results.reserve(sizes.size());

    std::ofstream csv(csvPath);
    if (!csv) throw std::runtime_error("Cannot open CSV: " + csvPath);
    csv << "n,naive_comparisons,bm_comparisons,naive_ms,bm_ms,has_majority\n";

    for (std::size_t n : sizes) {
        auto data = generateMajorityAtEnd(n);
        OpCounter cNaive, cBm;

        auto t0 = std::chrono::steady_clock::now();
        auto rNaive = majorityNaive(data, &cNaive);
        auto t1 = std::chrono::steady_clock::now();
        auto rBm = majorityBoyerMoore(data, &cBm);
        auto t2 = std::chrono::steady_clock::now();

        double naiveMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
        double bmMs    = std::chrono::duration<double, std::milli>(t2 - t1).count();

        bool hasMajority = rNaive.has_value();
        if (rNaive != rBm)
            throw std::runtime_error("Algorithms disagree at n=" + std::to_string(n));

        results.push_back({n, cNaive.comparisons, cBm.comparisons,
                           naiveMs, bmMs, hasMajority});

        csv << n << ',' << cNaive.comparisons << ',' << cBm.comparisons << ','
            << naiveMs << ',' << bmMs << ',' << (hasMajority ? 1 : 0) << '\n';
    }
    return results;
}

// ============================================================
//  main
// ============================================================

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "test") {
        return runTests();
    }

    if (argc > 1 && std::string(argv[1]) == "bench") {
        std::vector<std::size_t> sizes = {
            100, 500, 1000, 2000, 5000, 10000, 20000
        };
        if (argc > 2) {
            sizes.clear();
            std::string s = argv[2];
            std::size_t pos = 0;
            while (pos < s.size()) {
                auto comma = s.find(',', pos);
                if (comma == std::string::npos) comma = s.size();
                sizes.push_back(static_cast<std::size_t>(
                    std::stoull(s.substr(pos, comma - pos))));
                pos = comma + 1;
            }
        }
        std::string csvPath = (argc > 3) ? argv[3] : "results.csv";
        try {
            auto res = runBenchmark(sizes, csvPath);
            std::cout << "Benchmark done. CSV: " << csvPath << "\n";
            for (const auto& r : res)
                std::cout << "n=" << r.n
                          << " naive_cmp=" << r.naiveComparisons
                          << " bm_cmp=" << r.bmComparisons
                          << " naive_ms=" << r.naiveMs
                          << " bm_ms=" << r.bmMs << "\n";
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }
        return 0;
    }

    std::cout << "Enter n and array elements:\n";
    auto a = readArray(std::cin);

    OpCounter cNaive, cBm;
    auto rNaive = majorityNaive(a, &cNaive);
    auto rBm    = majorityBoyerMoore(a, &cBm);

    std::cout << "Naive: ";       printResult(rNaive, std::cout);
    std::cout << "Naive comparisons: " << cNaive.comparisons << "\n";
    std::cout << "Boyer-Moore: "; printResult(rBm, std::cout);
    std::cout << "BM comparisons: " << cBm.comparisons << "\n";

    if (rNaive != rBm) {
        std::cerr << "ERROR: algorithms disagree\n";
        return 2;
    }
    return 0;
}