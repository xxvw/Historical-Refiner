#include "indicators/IndicatorRegistry.hpp"

#include "indicators/AtrIndicator.hpp"
#include "indicators/BollingerBandsIndicator.hpp"
#include "indicators/EmaIndicator.hpp"
#include "indicators/MacdIndicator.hpp"
#include "indicators/MomentumIndicator.hpp"
#include "indicators/RocIndicator.hpp"
#include "indicators/RsiIndicator.hpp"
#include "indicators/SmaIndicator.hpp"
#include "indicators/StochasticIndicator.hpp"

namespace historical_refiner {

IndicatorRegistry IndicatorRegistry::defaultRegistry() {
    IndicatorRegistry registry;

    for (const auto period : {5, 10, 20, 50, 100, 200}) {
        registry.add(std::make_unique<SmaIndicator>(period));
    }
    for (const auto period : {5, 10, 20, 50, 100, 200}) {
        registry.add(std::make_unique<EmaIndicator>(period));
    }
    for (const auto period : {7, 14, 21}) {
        registry.add(std::make_unique<RsiIndicator>(period));
    }

    registry.add(std::make_unique<BollingerBandsIndicator>(20, 2.0));

    for (const auto period : {7, 14, 21}) {
        registry.add(std::make_unique<AtrIndicator>(period));
    }

    registry.add(std::make_unique<MacdIndicator>(12, 26, 9));
    registry.add(std::make_unique<StochasticIndicator>(14, 3));

    for (const auto period : {10, 20}) {
        registry.add(std::make_unique<RocIndicator>(period));
    }
    for (const auto period : {10, 20}) {
        registry.add(std::make_unique<MomentumIndicator>(period));
    }

    return registry;
}

void IndicatorRegistry::add(std::unique_ptr<Indicator> indicator) {
    indicators_.push_back(std::move(indicator));
}

std::vector<std::string> IndicatorRegistry::columnNames() const {
    std::vector<std::string> names;
    for (const auto& indicator : indicators_) {
        const auto indicatorNames = indicator->columnNames();
        names.insert(names.end(), indicatorNames.begin(), indicatorNames.end());
    }
    return names;
}

std::vector<std::optional<double>> IndicatorRegistry::update(const Candle& candle) {
    std::vector<std::optional<double>> values;
    for (const auto& indicator : indicators_) {
        const auto indicatorValues = indicator->update(candle);
        values.insert(values.end(), indicatorValues.begin(), indicatorValues.end());
    }
    return values;
}

} // namespace historical_refiner
