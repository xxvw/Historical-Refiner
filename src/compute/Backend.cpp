#include "compute/Backend.hpp"

#include <stdexcept>

namespace historical_refiner {

BackendPreference parseBackendPreference(const std::string& value) {
    if (value == "auto") {
        return BackendPreference::Auto;
    }
    if (value == "cpu") {
        return BackendPreference::Cpu;
    }
    if (value == "gpu") {
        return BackendPreference::Gpu;
    }
    throw std::invalid_argument("invalid backend: " + value + " (expected auto, cpu, or gpu)");
}

BackendInfo resolveBackend(BackendPreference preference) {
    const bool gpuAvailable = isMetalGpuAvailable();
    const std::string gpuName = gpuAvailable ? metalGpuName() : "";

    if (preference == BackendPreference::Cpu) {
        return {BackendKind::Cpu, "CPU", gpuAvailable, gpuAvailable ? "GPU available but CPU was requested" : "GPU unavailable"};
    }

    if (gpuAvailable) {
        return {BackendKind::Gpu, gpuName.empty() ? "GPU" : gpuName, true, "GPU is available for accelerated backends"};
    }

    return {BackendKind::Cpu,
            "CPU",
            false,
            preference == BackendPreference::Gpu ? "GPU was requested but no supported GPU backend is available; using CPU"
                                                : "No supported GPU backend is available; using CPU"};
}

const char* backendKindName(BackendKind kind) {
    return kind == BackendKind::Gpu ? "gpu" : "cpu";
}

} // namespace historical_refiner
