#include "io.h"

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