#include "indicators/RsiIndicator.hpp"

#include <algorithm>
#include <stdexcept>

namespace historical_refiner {

RsiIndicator::RsiIndicator(std::size_t period) : period_(period) {
    if (period_ == 0) {
        throw std::invalid_argument("RSI period must be greater than zero");
    }
}

std::vector<std::string> RsiIndicator::columnNames() const {
    return {"rsi_" + std::to_string(period_)};
}

std::vector<std::optional<double>> RsiIndicator::update(const Candle& candle) {
    if (!hasPreviousClose_) {
        previousClose_ = candle.close;
        hasPreviousClose_ = true;
        return {std::nullopt};
    }

    const double change = candle.close - previousClose_;
    previousClose_ = candle.close;
    const double gain = std::max(change, 0.0);
    const double loss = std::max(-change, 0.0);
    ++changeCount_;

    if (!initialized_) {
        warmupGain_ += gain;
        warmupLoss_ += loss;
        if (changeCount_ < period_) {
            return {std::nullopt};
        }

        averageGain_ = warmupGain_ / static_cast<double>(period_);
        averageLoss_ = warmupLoss_ / static_cast<double>(period_);
        initialized_ = true;
    } else {
        averageGain_ = ((averageGain_ * static_cast<double>(period_ - 1)) + gain) / static_cast<double>(period_);
        averageLoss_ = ((averageLoss_ * static_cast<double>(period_ - 1)) + loss) / static_cast<double>(period_);
    }

    if (averageLoss_ == 0.0) {
        return {100.0};
    }

    const double relativeStrength = averageGain_ / averageLoss_;
    return {100.0 - (100.0 / (1.0 + relativeStrength))};
}

} // namespace historical_refiner
