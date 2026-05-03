#pragma once

#include "indicators/Indicator.hpp"

#include <cstddef>

namespace historical_refiner {

class RsiIndicator : public Indicator {
public:
    explicit RsiIndicator(std::size_t period);

    std::vector<std::string> columnNames() const override;
    std::vector<std::optional<double>> update(const Candle& candle) override;

private:
    std::size_t period_;
    std::size_t changeCount_ = 0;
    double previousClose_ = 0.0;
    bool hasPreviousClose_ = false;
    double averageGain_ = 0.0;
    double averageLoss_ = 0.0;
    double warmupGain_ = 0.0;
    double warmupLoss_ = 0.0;
    bool initialized_ = false;
};

} // namespace historical_refiner
