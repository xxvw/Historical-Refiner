#pragma once

#include "indicators/Indicator.hpp"
#include "util/RollingWindow.hpp"

#include <cstddef>

namespace historical_refiner {

class BollingerBandsIndicator : public Indicator {
public:
    BollingerBandsIndicator(std::size_t period, double sigma);

    std::vector<std::string> columnNames() const override;
    std::vector<std::optional<double>> update(const Candle& candle) override;

private:
    std::size_t period_;
    double sigma_;
    RollingWindow<double> values_;
    double sum_ = 0.0;
    double sumSquares_ = 0.0;
};

} // namespace historical_refiner
