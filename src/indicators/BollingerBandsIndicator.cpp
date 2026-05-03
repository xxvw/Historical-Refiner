#include "indicators/BollingerBandsIndicator.hpp"

#include <algorithm>
#include <cmath>
#include <sstream>
#include <stdexcept>

namespace historical_refiner {

namespace {

std::string sigmaLabel(double sigma) {
    std::ostringstream stream;
    stream << sigma;
    std::string text = stream.str();
    for (char& c : text) {
        if (c == '.') {
            c = '_';
        }
    }
    return text;
}

} // namespace

BollingerBandsIndicator::BollingerBandsIndicator(std::size_t period, double sigma) : period_(period), sigma_(sigma), values_(period) {
    if (period_ == 0) {
        throw std::invalid_argument("Bollinger period must be greater than zero");
    }
}

std::vector<std::string> BollingerBandsIndicator::columnNames() const {
    const std::string suffix = std::to_string(period_) + "_" + sigmaLabel(sigma_);
    return {"bb_mid_" + suffix, "bb_upper_" + suffix, "bb_lower_" + suffix};
}

std::vector<std::optional<double>> BollingerBandsIndicator::update(const Candle& candle) {
    const auto evicted = values_.push(candle.close);
    sum_ += candle.close;
    sumSquares_ += candle.close * candle.close;

    if (evicted) {
        sum_ -= *evicted;
        sumSquares_ -= *evicted * *evicted;
    }

    if (values_.size() < period_) {
        return {std::nullopt, std::nullopt, std::nullopt};
    }

    const double period = static_cast<double>(period_);
    const double mean = sum_ / period;
    const double variance = std::max(0.0, (sumSquares_ / period) - (mean * mean));
    const double stddev = std::sqrt(variance);
    return {mean, mean + sigma_ * stddev, mean - sigma_ * stddev};
}

} // namespace historical_refiner
