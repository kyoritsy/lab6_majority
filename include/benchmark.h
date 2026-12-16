#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <cstddef>

struct BenchmarkResult {
    std::size_t n;
    std::uint64_t naiveComparisons;
    std::uint64_t bmComparisons;
    double naiveMs;
    double bmMs;
    bool hasMajority;
};

std::vector<long long> generateMajorityAtEnd(std::size_t n);

std::vector<BenchmarkResult> runBenchmark(
    const std::vector<std::size_t>& sizes,
    const std::string& csvPath
);