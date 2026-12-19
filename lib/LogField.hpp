#pragma once

#include <cstdint>
#include <vector>

struct LogField {
    std::vector<double> value;
    std::vector<std::uint64_t> time;
};
