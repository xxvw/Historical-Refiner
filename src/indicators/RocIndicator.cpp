#include "indicators/RocIndicator.hpp"

#include <stdexcept>

namespace historical_refiner {

RocIndicator::RocIndicator(std::size_t period) : period_(period), closes_(period) {
    if (period_ == 0) {
        throw std::invalid_argument("ROC period must be greater than zero");
    }
}

std::vector<std::string> RocIndicator::columnNames() const {
    return {"roc_" + std::to_string(period_)};
}

std::vector<std::optional<double>> RocIndicator::update(const Candle& candle) {
    if (!closes_.full()) {
        closes_.push(candle.close);
        return {std::nullopt};
    }

    const double oldClose = closes_.front();
    closes_.push(candle.close);

    if (oldClose == 0.0) {
        return {std::nullopt};
    }

    return {((candle.close / oldClose) - 1.0) * 100.0};
}

} // namespace historical_refiner
