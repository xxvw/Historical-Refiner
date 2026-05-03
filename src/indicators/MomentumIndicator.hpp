#pragma once

#include "indicators/Indicator.hpp"
#include "util/RollingWindow.hpp"

#include <cstddef>

namespace historical_refiner {

class MomentumIndicator : public Indicator {
public:
    explicit MomentumIndicator(std::size_t period);

    std::vector<std::string> columnNames() const override;
    std::vector<std::optional<double>> update(const Candle& candle) override;

private:
    std::size_t period_;
    RollingWindow<double> closes_;
};

} // namespace historical_refiner
