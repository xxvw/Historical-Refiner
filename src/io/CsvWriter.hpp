#pragma once

#include "domain/Candle.hpp"

#include <fstream>
#include <optional>
#include <string>
#include <vector>

namespace historical_refiner {

class CsvWriter {
public:
    explicit CsvWriter(const std::string& path);

    void writeHeader(const std::vector<std::string>& indicatorColumns);
    void writeRow(const Candle& candle, const std::vector<std::optional<double>>& indicatorValues);

private:
    std::ofstream output_;
    std::vector<char> buffer_;
};

} // namespace historical_refiner
