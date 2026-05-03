#pragma once

#include "domain/Candle.hpp"

#include <optional>
#include <string>
#include <vector>

namespace historical_refiner {

class Indicator {
public:
    virtual ~Indicator() = default;

    virtual std::vector<std::string> columnNames() const = 0;
    virtual std::vector<std::optional<double>> update(const Candle& candle) = 0;
};

} // namespace historical_refiner
