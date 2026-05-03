#pragma once

#include "indicators/EmaIndicator.hpp"
#include "indicators/Indicator.hpp"

#include <cstddef>

namespace historical_refiner {

class MacdIndicator : public Indicator {
public:
    MacdIndicator(std::size_t shortPeriod, std::size_t longPeriod, std::size_t signalPeriod);

    std::vector<std::string> columnNames() const override;
    std::vector<std::optional<double>> update(const Candle& candle) override;

private:
    std::size_t shortPeriod_;
    std::size_t longPeriod_;
    std::size_t signalPeriod_;
    EmaIndicator shortEma_;
    EmaIndicator longEma_;
    EmaIndicator signalEma_;
};

} // namespace historical_refiner
