#pragma once

#include <string>

namespace historical_refiner {

enum class BackendKind {
    Cpu,
    Gpu
};

enum class BackendPreference {
    Auto,
    Cpu,
    Gpu
};

struct BackendInfo {
    BackendKind kind;
    std::string name;
    bool gpuAvailable;
    std::string note;
};

BackendPreference parseBackendPreference(const std::string& value);
BackendInfo resolveBackend(BackendPreference preference);
const char* backendKindName(BackendKind kind);

bool isMetalGpuAvailable();
std::string metalGpuName();

} // namespace historical_refiner
