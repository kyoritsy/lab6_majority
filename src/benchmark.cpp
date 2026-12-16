#include "benchmark.h"
#include "majority.h"

#include <chrono>
#include <fstream>
#include <stdexcept>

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