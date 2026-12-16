#include "boyer_moore_majority.h"

std::optional<long long> majorityBoyerMoore(
    const std::vector<long long>& a,
    OpCounter* counter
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