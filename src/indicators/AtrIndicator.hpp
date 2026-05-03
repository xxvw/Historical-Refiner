#pragma once

#include "indicators/Indicator.hpp"

#include <cstddef>

namespace historical_refiner {

class AtrIndicator : public Indicator {
public:
    explicit AtrIndicator(std::size_t period);

    std::vector<std::string> columnNames() const override;
    std::vector<std::optional<double>> update(const Candle& candle) override;

private:
    std::size_t period_;
    std::size_t count_ = 0;
    double previousClose_ = 0.0;
    bool hasPreviousClose_ = false;
    double warmupSum_ = 0.0;
    double atr_ = 0.0;
    bool initialized_ = false;
};

} // namespace historical_refiner
