#include "indicators/SmaIndicator.hpp"

#include <stdexcept>

namespace historical_refiner {

SmaIndicator::SmaIndicator(std::size_t period) : period_(period), values_(period) {
    if (period_ == 0) {
        throw std::invalid_argument("SMA period must be greater than zero");
    }
}

std::vector<std::string> SmaIndicator::columnNames() const {
    return {"sma_" + std::to_string(period_)};
}

std::vector<std::optional<double>> SmaIndicator::update(const Candle& candle) {
    const auto evicted = values_.push(candle.close);
    sum_ += candle.close;

    if (evicted) {
        sum_ -= *evicted;
    }

    if (values_.size() < period_) {
        return {std::nullopt};
    }

    return {sum_ / static_cast<double>(period_)};
}

} // namespace historical_refiner
