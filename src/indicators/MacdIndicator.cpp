#include "indicators/MacdIndicator.hpp"

#include <stdexcept>

namespace historical_refiner {

MacdIndicator::MacdIndicator(std::size_t shortPeriod, std::size_t longPeriod, std::size_t signalPeriod)
    : shortPeriod_(shortPeriod),
      longPeriod_(longPeriod),
      signalPeriod_(signalPeriod),
      shortEma_(shortPeriod),
      longEma_(longPeriod),
      signalEma_(signalPeriod) {
    if (shortPeriod_ >= longPeriod_) {
        throw std::invalid_argument("MACD short period must be smaller than long period");
    }
}

std::vector<std::string> MacdIndicator::columnNames() const {
    const std::string suffix = std::to_string(shortPeriod_) + "_" + std::to_string(longPeriod_) + "_" + std::to_string(signalPeriod_);
    return {"macd_" + suffix, "macd_signal_" + suffix, "macd_hist_" + suffix};
}

std::vector<std::optional<double>> MacdIndicator::update(const Candle& candle) {
    const auto shortValue = shortEma_.update(candle)[0];
    const auto longValue = longEma_.update(candle)[0];
    if (!shortValue || !longValue) {
        return {std::nullopt, std::nullopt, std::nullopt};
    }

    const double macdLine = *shortValue - *longValue;
    Candle macdCandle = candle;
    macdCandle.close = macdLine;
    const auto signalValue = signalEma_.update(macdCandle)[0];
    if (!signalValue) {
        return {macdLine, std::nullopt, std::nullopt};
    }

    return {macdLine, *signalValue, macdLine - *signalValue};
}

} // namespace historical_refiner
