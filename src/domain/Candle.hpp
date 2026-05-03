#pragma once

#include <string>

namespace historical_refiner {

struct Candle {
    std::string timestamp;
    double open;
    double high;
    double low;
    double close;
    double volume;
};

} // namespace historical_refiner
