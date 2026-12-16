#include "io.h"
#include "majority.h"
#include "benchmark.h"
#include "tests.h"

#include <iostream>
#include <string>
#include <vector>
#include <cstddef>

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