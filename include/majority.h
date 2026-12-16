#pragma once

#include <vector>
#include <optional>
#include <cstdint>

struct OpCounter {
    std::uint64_t comparisons = 0;
    void reset() { comparisons = 0; }
};

std::optional<long long> majorityNaive(
    const std::vector<long long>& a,
    OpCounter* counter = nullptr
);

std::optional<long long> majorityBoyerMoore(
    const std::vector<long long>& a,
    OpCounter* counter = nullptr
);