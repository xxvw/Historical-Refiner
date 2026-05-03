#include "indicators/MomentumIndicator.hpp"

#include <stdexcept>

namespace historical_refiner {

MomentumIndicator::MomentumIndicator(std::size_t period) : period_(period), closes_(period) {
    if (period_ == 0) {
        throw std::invalid_argument("Momentum period must be greater than zero");
    }
}

std::vector<std::string> MomentumIndicator::columnNames() const {
    return {"momentum_" + std::to_string(period_)};
}

std::vector<std::optional<double>> MomentumIndicator::update(const Candle& candle) {
    if (!closes_.full()) {
        closes_.push(candle.close);
        return {std::nullopt};
    }

    const double oldClose = closes_.front();
    closes_.push(candle.close);
    return {candle.close - oldClose};
}

} // namespace historical_refiner
