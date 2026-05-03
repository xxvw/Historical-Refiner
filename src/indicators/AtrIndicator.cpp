#include "indicators/AtrIndicator.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace historical_refiner {

AtrIndicator::AtrIndicator(std::size_t period) : period_(period) {
    if (period_ == 0) {
        throw std::invalid_argument("ATR period must be greater than zero");
    }
}

std::vector<std::string> AtrIndicator::columnNames() const {
    return {"atr_" + std::to_string(period_)};
}

std::vector<std::optional<double>> AtrIndicator::update(const Candle& candle) {
    double trueRange = candle.high - candle.low;
    if (hasPreviousClose_) {
        trueRange = std::max({trueRange, std::fabs(candle.high - previousClose_), std::fabs(candle.low - previousClose_)});
    }
    previousClose_ = candle.close;
    hasPreviousClose_ = true;
    ++count_;

    if (!initialized_) {
        warmupSum_ += trueRange;
        if (count_ < period_) {
            return {std::nullopt};
        }

        atr_ = warmupSum_ / static_cast<double>(period_);
        initialized_ = true;
        return {atr_};
    }

    atr_ = ((atr_ * static_cast<double>(period_ - 1)) + trueRange) / static_cast<double>(period_);
    return {atr_};
}

} // namespace historical_refiner
