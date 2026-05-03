#pragma once

#include "compute/Backend.hpp"

#include <string>
#include <vector>

namespace historical_refiner {

struct BatchJob {
    std::string inputPath;
    std::string outputPath;
};

class BatchProcessor {
public:
    void run(const std::string& inputPath, const std::string& outputPath, BackendPreference backendPreference = BackendPreference::Auto);
    void runMany(const std::vector<BatchJob>& jobs, BackendPreference backendPreference, std::size_t maxWorkers);
};

} // namespace historical_refiner
