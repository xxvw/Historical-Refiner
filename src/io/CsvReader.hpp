#pragma once

#include "domain/Candle.hpp"

#include <fstream>
#include <string>
#include <vector>

namespace historical_refiner {

class CsvReader {
public:
    explicit CsvReader(const std::string& path);

    void validateHeader();
    bool read(Candle& candle);
    std::size_t lineNumber() const;

private:
    std::ifstream input_;
    std::vector<char> buffer_;
    std::size_t lineNumber_ = 0;
};

} // namespace historical_refiner
