#include "app/BatchProcessor.hpp"

#include <exception>
#include <iostream>
#include <optional>
#include <thread>
#include <string>
#include <vector>

namespace {

void printUsage() {
    std::cerr << "Usage: historical-refiner --input <input.csv> --output <output.csv> [--backend auto|cpu|gpu] [--jobs N]\n"
              << "Repeat --input/--output pairs to process multiple files in parallel.\n";
}

std::size_t parseJobs(const std::string& value) {
    try {
        const auto jobs = static_cast<std::size_t>(std::stoul(value));
        if (jobs == 0) {
            throw std::invalid_argument("zero");
        }
        return jobs;
    } catch (const std::exception&) {
        throw std::invalid_argument("--jobs must be a positive integer");
    }
}

} // namespace

int main(int argc, char* argv[]) {
    std::vector<std::string> inputPaths;
    std::vector<std::string> outputPaths;
    auto backendPreference = historical_refiner::BackendPreference::Auto;
    std::size_t jobs = std::max(1u, std::thread::hardware_concurrency());

    try {
        for (int i = 1; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg == "--input" && i + 1 < argc) {
                inputPaths.push_back(argv[++i]);
            } else if (arg == "--output" && i + 1 < argc) {
                outputPaths.push_back(argv[++i]);
            } else if (arg == "--backend" && i + 1 < argc) {
                backendPreference = historical_refiner::parseBackendPreference(argv[++i]);
            } else if (arg == "--jobs" && i + 1 < argc) {
                jobs = parseJobs(argv[++i]);
            } else if (arg == "--help" || arg == "-h") {
                printUsage();
                return 0;
            } else {
                std::cerr << "Unknown or incomplete argument: " << arg << '\n';
                printUsage();
                return 2;
            }
        }

        if (inputPaths.empty() || outputPaths.empty() || inputPaths.size() != outputPaths.size()) {
            printUsage();
            return 2;
        }

        std::vector<historical_refiner::BatchJob> batchJobs;
        batchJobs.reserve(inputPaths.size());
        for (std::size_t i = 0; i < inputPaths.size(); ++i) {
            batchJobs.push_back({inputPaths[i], outputPaths[i]});
        }

        historical_refiner::BatchProcessor processor;
        if (batchJobs.size() == 1) {
            processor.run(batchJobs[0].inputPath, batchJobs[0].outputPath, backendPreference);
        } else {
            processor.runMany(batchJobs, backendPreference, jobs);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
