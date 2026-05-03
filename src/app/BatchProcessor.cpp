#include "app/BatchProcessor.hpp"

#include "domain/Candle.hpp"
#include "indicators/IndicatorRegistry.hpp"
#include "io/CsvReader.hpp"
#include "io/CsvWriter.hpp"

#include <algorithm>
#include <atomic>
#include <exception>
#include <mutex>
#include <stdexcept>
#include <thread>

namespace historical_refiner {

void BatchProcessor::run(const std::string& inputPath, const std::string& outputPath, BackendPreference backendPreference) {
    const auto backend = resolveBackend(backendPreference);
    (void)backend;

    CsvReader reader(inputPath);
    reader.validateHeader();

    auto registry = IndicatorRegistry::defaultRegistry();

    CsvWriter writer(outputPath);
    writer.writeHeader(registry.columnNames());

    Candle candle;
    while (reader.read(candle)) {
        writer.writeRow(candle, registry.update(candle));
    }
}

void BatchProcessor::runMany(const std::vector<BatchJob>& jobs, BackendPreference backendPreference, std::size_t maxWorkers) {
    if (jobs.empty()) {
        throw std::runtime_error("no batch jobs were provided");
    }

    const std::size_t workerCount = std::max<std::size_t>(1, std::min(maxWorkers == 0 ? std::size_t{1} : maxWorkers, jobs.size()));
    std::atomic<std::size_t> nextJob{0};
    std::mutex errorMutex;
    std::exception_ptr firstError;
    std::vector<std::thread> workers;
    workers.reserve(workerCount);

    for (std::size_t worker = 0; worker < workerCount; ++worker) {
        workers.emplace_back([&, worker]() {
            (void)worker;
            while (true) {
                const std::size_t index = nextJob.fetch_add(1);
                if (index >= jobs.size()) {
                    return;
                }

                try {
                    run(jobs[index].inputPath, jobs[index].outputPath, backendPreference);
                } catch (...) {
                    std::lock_guard<std::mutex> lock(errorMutex);
                    if (!firstError) {
                        firstError = std::current_exception();
                    }
                    return;
                }
            }
        });
    }

    for (auto& worker : workers) {
        worker.join();
    }

    if (firstError) {
        std::rethrow_exception(firstError);
    }
}

} // namespace historical_refiner
