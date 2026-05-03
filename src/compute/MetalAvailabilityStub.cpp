#include "compute/Backend.hpp"

namespace historical_refiner {

bool isMetalGpuAvailable() {
    return false;
}

std::string metalGpuName() {
    return "";
}

} // namespace historical_refiner
