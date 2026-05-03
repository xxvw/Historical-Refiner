#pragma once

#include "domain/Candle.hpp"
#include "indicators/Indicator.hpp"

#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace historical_refiner {

class IndicatorRegistry {
public:
    static IndicatorRegistry defaultRegistry();

    void add(std::unique_ptr<Indicator> indicator);
    std::vector<std::string> columnNames() const;
    std::vector<std::optional<double>> update(const Candle& candle);

private:
    std::vector<std::unique_ptr<Indicator>> indicators_;
};

} // namespace historical_refiner
