#pragma once

#include "indicators/Indicator.hpp"
#include "util/RollingWindow.hpp"

#include <cstddef>

namespace historical_refiner {

class SmaIndicator : public Indicator {
public:
    explicit SmaIndicator(std::size_t period);

    std::vector<std::string> columnNames() const override;
    std::vector<std::optional<double>> update(const Candle& candle) override;

private:
    std::size_t period_;
    RollingWindow<double> values_;
    double sum_ = 0.0;
};

} // namespace historical_refiner
