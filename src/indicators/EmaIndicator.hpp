#pragma once

#include "indicators/Indicator.hpp"

#include <cstddef>

namespace historical_refiner {

class EmaIndicator : public Indicator {
public:
    explicit EmaIndicator(std::size_t period);

    std::vector<std::string> columnNames() const override;
    std::vector<std::optional<double>> update(const Candle& candle) override;

private:
    std::size_t period_;
    std::size_t count_ = 0;
    double warmupSum_ = 0.0;
    double ema_ = 0.0;
    bool initialized_ = false;
};

} // namespace historical_refiner
