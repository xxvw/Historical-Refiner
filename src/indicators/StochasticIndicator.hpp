#pragma once

#include "indicators/Indicator.hpp"
#include "util/RollingWindow.hpp"

#include <cstddef>

namespace historical_refiner {

class StochasticIndicator : public Indicator {
public:
    StochasticIndicator(std::size_t kPeriod, std::size_t dPeriod);

    std::vector<std::string> columnNames() const override;
    std::vector<std::optional<double>> update(const Candle& candle) override;

private:
    std::size_t kPeriod_;
    std::size_t dPeriod_;
    RollingWindow<double> highs_;
    RollingWindow<double> lows_;
    RollingWindow<double> kValues_;
    double kSum_ = 0.0;
};

} // namespace historical_refiner
