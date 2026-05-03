#include "app/BatchProcessor.hpp"
#include "compute/Backend.hpp"
#include "util/RollingWindow.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace {

void require(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(1);
    }
}

std::string readFile(const std::filesystem::path& path) {
    std::ifstream in(path);
    std::ostringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

void writeFile(const std::filesystem::path& path, const std::string& content) {
    std::ofstream out(path);
    out << content;
}

void testPipelineWritesHeaderRowsAndEmptyWarmupFields() {
    const auto dir = std::filesystem::temp_directory_path() / "historical_refiner_pipeline_test";
    std::filesystem::create_directories(dir);
    const auto input = dir / "input.csv";
    const auto output = dir / "output.csv";

    writeFile(input,
              "timestamp,open,high,low,close,volume\n"
              "2024-01-01 00:00:00,1,1,1,1,100\n"
              "2024-01-01 00:01:00,2,2,2,2,100\n"
              "2024-01-01 00:02:00,3,3,3,3,100\n"
              "2024-01-01 00:03:00,4,4,4,4,100\n"
              "2024-01-01 00:04:00,5,5,5,5,100\n");

    historical_refiner::BatchProcessor processor;
    processor.run(input.string(), output.string());

    const auto content = readFile(output);
    require(content.find("timestamp,open,high,low,close,volume,sma_5") == 0, "header includes original and indicator columns");
    require(content.find("macd_12_26_9,macd_signal_12_26_9,macd_hist_12_26_9") != std::string::npos, "header includes macd columns");
    require(content.find("2024-01-01 00:00:00,1,1,1,1,100,,,,") != std::string::npos, "warmup fields are empty");
    require(content.find("2024-01-01 00:04:00,5,5,5,5,100,3") != std::string::npos, "sma_5 is written when available");
}

void testInvalidHeaderFails() {
    const auto dir = std::filesystem::temp_directory_path() / "historical_refiner_invalid_header_test";
    std::filesystem::create_directories(dir);
    const auto input = dir / "input.csv";
    const auto output = dir / "output.csv";

    writeFile(input,
              "timestamp,open,high,low,close\n"
              "2024-01-01 00:00:00,1,1,1,1\n");

    historical_refiner::BatchProcessor processor;
    try {
        processor.run(input.string(), output.string());
    } catch (const std::exception& error) {
        require(std::string(error.what()).find("header") != std::string::npos, "invalid header error mentions header");
        return;
    }

    require(false, "invalid header should throw");
}

void testInvalidNumberFailsWithLineNumber() {
    const auto dir = std::filesystem::temp_directory_path() / "historical_refiner_invalid_number_test";
    std::filesystem::create_directories(dir);
    const auto input = dir / "input.csv";
    const auto output = dir / "output.csv";

    writeFile(input,
              "timestamp,open,high,low,close,volume\n"
              "2024-01-01 00:00:00,1,1,1,bad,100\n");

    historical_refiner::BatchProcessor processor;
    try {
        processor.run(input.string(), output.string());
    } catch (const std::exception& error) {
        const std::string message = error.what();
        require(message.find("line 2") != std::string::npos, "invalid number error includes line number");
        return;
    }

    require(false, "invalid number should throw");
}

void testFixedRollingWindowRetainsConfiguredCapacity() {
    historical_refiner::RollingWindow<double> window(3);

    window.push(1.0);
    window.push(2.0);
    window.push(3.0);
    window.push(4.0);

    require(window.size() == 3, "rolling window keeps fixed capacity");
    require(window.front() == 2.0, "rolling window evicts oldest value");
}

void testBackendAutoFallsBackToAvailableBackend() {
    const auto backend = historical_refiner::resolveBackend(historical_refiner::BackendPreference::Auto);

    require(!backend.name.empty(), "resolved backend has a name");
    require(backend.kind == historical_refiner::BackendKind::Cpu || backend.kind == historical_refiner::BackendKind::Gpu,
            "auto backend resolves to cpu or gpu");
}

void testBatchProcessorRunsMultipleFiles() {
    const auto dir = std::filesystem::temp_directory_path() / "historical_refiner_multi_file_test";
    std::filesystem::create_directories(dir);
    const auto inputA = dir / "a.csv";
    const auto inputB = dir / "b.csv";
    const auto outputA = dir / "a.out.csv";
    const auto outputB = dir / "b.out.csv";

    const std::string csv =
        "timestamp,open,high,low,close,volume\n"
        "2024-01-01 00:00:00,1,1,1,1,100\n"
        "2024-01-01 00:01:00,2,2,2,2,100\n"
        "2024-01-01 00:02:00,3,3,3,3,100\n"
        "2024-01-01 00:03:00,4,4,4,4,100\n"
        "2024-01-01 00:04:00,5,5,5,5,100\n";

    writeFile(inputA, csv);
    writeFile(inputB, csv);

    historical_refiner::BatchProcessor processor;
    processor.runMany({{inputA.string(), outputA.string()}, {inputB.string(), outputB.string()}},
                      historical_refiner::BackendPreference::Auto,
                      2);

    require(readFile(outputA).find("sma_5") != std::string::npos, "first output is written");
    require(readFile(outputB).find("sma_5") != std::string::npos, "second output is written");
}

} // namespace

int main() {
    testPipelineWritesHeaderRowsAndEmptyWarmupFields();
    testInvalidHeaderFails();
    testInvalidNumberFailsWithLineNumber();
    testFixedRollingWindowRetainsConfiguredCapacity();
    testBackendAutoFallsBackToAvailableBackend();
    testBatchProcessorRunsMultipleFiles();
    return 0;
}
