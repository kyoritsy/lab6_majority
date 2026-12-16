#pragma once

#include <vector>
#include <optional>
#include <iostream>

std::vector<long long> readArray(std::istream& in);
void printResult(const std::optional<long long>& res, std::ostream& out);