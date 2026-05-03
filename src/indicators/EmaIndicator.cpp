#include "indicators/EmaIndicator.hpp"

#include <stdexcept>

namespace historical_refiner {

EmaIndicator::EmaIndicator(std::size_t period) : period_(period) {
    if (period_ == 0) {
        throw std::invalid_argument("EMA period must be greater than zero");
    }
}

std::vector<std::string> EmaIndicator::columnNames() const {
    return {"ema_" + std::to_string(period_)};
}

std::vector<std::optional<double>> EmaIndicator::update(const Candle& candle) {
    ++count_;

    if (!initialized_) {
        warmupSum_ += candle.close;
        if (count_ < period_) {
            return {std::nullopt};
        }

        ema_ = warmupSum_ / static_cast<double>(period_);
        initialized_ = true;
        return {ema_};
    }

    const double multiplier = 2.0 / (static_cast<double>(period_) + 1.0);
    ema_ = ((candle.close - ema_) * multiplier) + ema_;
    return {ema_};
}

} // namespace historical_refiner
