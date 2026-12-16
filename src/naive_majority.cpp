#include "naive_majority.h"

std::optional<long long> majorityNaive(
    const std::vector<long long>& a,
    OpCounter* counter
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