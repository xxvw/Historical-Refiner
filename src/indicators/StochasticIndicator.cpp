#include "indicators/StochasticIndicator.hpp"

#include <algorithm>
#include <stdexcept>

namespace historical_refiner {

StochasticIndicator::StochasticIndicator(std::size_t kPeriod, std::size_t dPeriod)
    : kPeriod_(kPeriod), dPeriod_(dPeriod), highs_(kPeriod), lows_(kPeriod), kValues_(dPeriod) {
    if (kPeriod_ == 0 || dPeriod_ == 0) {
        throw std::invalid_argument("Stochastic periods must be greater than zero");
    }
}

std::vector<std::string> StochasticIndicator::columnNames() const {
    const std::string suffix = std::to_string(kPeriod_) + "_" + std::to_string(dPeriod_);
    return {"stoch_k_" + suffix, "stoch_d_" + suffix};
}

std::vector<std::optional<double>> StochasticIndicator::update(const Candle& candle) {
    highs_.push(candle.high);
    lows_.push(candle.low);

    if (highs_.size() < kPeriod_) {
        return {std::nullopt, std::nullopt};
    }

    double lowestLow = lows_.at(0);
    double highestHigh = highs_.at(0);
    for (std::size_t i = 1; i < kPeriod_; ++i) {
        lowestLow = std::min(lowestLow, lows_.at(i));
        highestHigh = std::max(highestHigh, highs_.at(i));
    }
    if (highestHigh == lowestLow) {
        return {std::nullopt, std::nullopt};
    }

    const double k = ((candle.close - lowestLow) / (highestHigh - lowestLow)) * 100.0;
    const auto evictedK = kValues_.push(k);
    kSum_ += k;
    if (evictedK) {
        kSum_ -= *evictedK;
    }

    if (kValues_.size() < dPeriod_) {
        return {k, std::nullopt};
    }

    return {k, kSum_ / static_cast<double>(dPeriod_)};
}

} // namespace historical_refiner
