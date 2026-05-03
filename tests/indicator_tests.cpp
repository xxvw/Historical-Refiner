#include "domain/Candle.hpp"
#include "indicators/AtrIndicator.hpp"
#include "indicators/BollingerBandsIndicator.hpp"
#include "indicators/EmaIndicator.hpp"
#include "indicators/MacdIndicator.hpp"
#include "indicators/MomentumIndicator.hpp"
#include "indicators/RocIndicator.hpp"
#include "indicators/RsiIndicator.hpp"
#include "indicators/SmaIndicator.hpp"
#include "indicators/StochasticIndicator.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

namespace {

historical_refiner::Candle candle(double open, double high, double low, double close) {
    return {"2024-01-01 00:00:00", open, high, low, close, 1000.0};
}

void require(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(1);
    }
}

void requireMissing(const std::optional<double>& value, const std::string& message) {
    require(!value.has_value(), message);
}

void requireNear(double actual, double expected, double tolerance, const std::string& message) {
    if (std::fabs(actual - expected) > tolerance) {
        std::cerr << "FAILED: " << message << " expected " << expected << " actual " << actual << '\n';
        std::exit(1);
    }
}

void requireValue(const std::optional<double>& value, double expected, double tolerance, const std::string& message) {
    require(value.has_value(), message + " should have value");
    requireNear(*value, expected, tolerance, message);
}

void testSmaRollingWarmupAndOutput() {
    historical_refiner::SmaIndicator sma(3);

    requireMissing(sma.update(candle(1, 1, 1, 1))[0], "sma first row is missing");
    requireMissing(sma.update(candle(2, 2, 2, 2))[0], "sma second row is missing");
    requireValue(sma.update(candle(3, 3, 3, 3))[0], 2.0, 1e-9, "sma first complete window");
    requireValue(sma.update(candle(4, 4, 4, 4))[0], 3.0, 1e-9, "sma rolls window");
}

void testEmaInitializesFromSmaThenRecurses() {
    historical_refiner::EmaIndicator ema(3);

    requireMissing(ema.update(candle(1, 1, 1, 1))[0], "ema first row is missing");
    requireMissing(ema.update(candle(2, 2, 2, 2))[0], "ema second row is missing");
    requireValue(ema.update(candle(3, 3, 3, 3))[0], 2.0, 1e-9, "ema initializes from sma");
    requireValue(ema.update(candle(4, 4, 4, 4))[0], 3.0, 1e-9, "ema recurses with multiplier");
}

void testRsiUsesWilderSmoothing() {
    historical_refiner::RsiIndicator rsi(3);

    requireMissing(rsi.update(candle(1, 1, 1, 1))[0], "rsi first row is missing");
    requireMissing(rsi.update(candle(2, 2, 2, 2))[0], "rsi second row is missing");
    requireMissing(rsi.update(candle(3, 3, 3, 3))[0], "rsi third row is missing");
    requireValue(rsi.update(candle(4, 4, 4, 4))[0], 100.0, 1e-9, "rsi all gains is 100");
    requireValue(rsi.update(candle(5, 5, 5, 3))[0], 66.6666666667, 1e-7, "rsi smooths one loss");
}

void testBollingerBandsUseRollingMeanAndStddev() {
    historical_refiner::BollingerBandsIndicator bb(3, 2.0);

    requireMissing(bb.update(candle(1, 1, 1, 1))[0], "bb first row is missing");
    requireMissing(bb.update(candle(2, 2, 2, 2))[0], "bb second row is missing");
    const auto values = bb.update(candle(3, 3, 3, 3));

    const double stddev = std::sqrt(2.0 / 3.0);
    requireValue(values[0], 2.0, 1e-9, "bb middle");
    requireValue(values[1], 2.0 + 2.0 * stddev, 1e-9, "bb upper");
    requireValue(values[2], 2.0 - 2.0 * stddev, 1e-9, "bb lower");
}

void testAtrUsesTrueRangeAndWilderSmoothing() {
    historical_refiner::AtrIndicator atr(3);

    requireMissing(atr.update(candle(10, 12, 9, 11))[0], "atr first row is missing");
    requireMissing(atr.update(candle(11, 13, 10, 12))[0], "atr second row is missing");
    requireValue(atr.update(candle(12, 17, 11, 15))[0], 4.0, 1e-9, "atr initial average");
    requireValue(atr.update(candle(15, 18, 14, 17))[0], 4.0, 1e-9, "atr wilder smoothing");
}

void testMacdProducesLineSignalAndHistogram() {
    historical_refiner::MacdIndicator macd(3, 6, 3);
    std::vector<std::optional<double>> latest;

    for (double close = 1; close <= 8; ++close) {
        latest = macd.update(candle(close, close, close, close));
    }

    require(latest[0].has_value(), "macd line is available after warmup");
    require(latest[1].has_value(), "macd signal is available after warmup");
    require(latest[2].has_value(), "macd histogram is available after warmup");
    requireNear(*latest[2], *latest[0] - *latest[1], 1e-9, "macd histogram equals line minus signal");
}

void testStochasticProducesKAndD() {
    historical_refiner::StochasticIndicator stoch(3, 2);

    requireMissing(stoch.update(candle(1, 10, 5, 7))[0], "stoch first row is missing");
    requireMissing(stoch.update(candle(1, 11, 4, 8))[0], "stoch second row is missing");
    const auto third = stoch.update(candle(1, 12, 3, 9));
    requireValue(third[0], 66.6666666667, 1e-7, "stoch k first available");
    requireMissing(third[1], "stoch d waits for smoothed values");
    const auto fourth = stoch.update(candle(1, 13, 2, 10));
    requireValue(fourth[0], 72.7272727273, 1e-7, "stoch k rolls");
    requireValue(fourth[1], 69.6969696970, 1e-7, "stoch d averages k values");
}

void testRocAndMomentumUseLookbackClose() {
    historical_refiner::RocIndicator roc(3);
    historical_refiner::MomentumIndicator momentum(3);

    for (double close : {10.0, 11.0, 12.0}) {
        requireMissing(roc.update(candle(close, close, close, close))[0], "roc warmup");
        requireMissing(momentum.update(candle(close, close, close, close))[0], "momentum warmup");
    }

    requireValue(roc.update(candle(15, 15, 15, 15))[0], 50.0, 1e-9, "roc lookback");
    requireValue(momentum.update(candle(15, 15, 15, 15))[0], 5.0, 1e-9, "momentum lookback");
}

} // namespace

int main() {
    testSmaRollingWarmupAndOutput();
    testEmaInitializesFromSmaThenRecurses();
    testRsiUsesWilderSmoothing();
    testBollingerBandsUseRollingMeanAndStddev();
    testAtrUsesTrueRangeAndWilderSmoothing();
    testMacdProducesLineSignalAndHistogram();
    testStochasticProducesKAndD();
    testRocAndMomentumUseLookbackClose();
    return 0;
}
