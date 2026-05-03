#include "io/CsvReader.hpp"

#include <charconv>
#include <cerrno>
#include <cstdlib>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace historical_refiner {

namespace {

std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, ',')) {
        fields.push_back(field);
    }
    if (!line.empty() && line.back() == ',') {
        fields.emplace_back();
    }
    return fields;
}

double parseDouble(const std::string& text, std::size_t lineNumber, const std::string& columnName) {
    double value = 0.0;
    const char* begin = text.data();
    const char* end = text.data() + text.size();

#if defined(__cpp_lib_to_chars) && __cpp_lib_to_chars >= 201611L
    const auto result = std::from_chars(begin, end, value);
    if (result.ec == std::errc{} && result.ptr == end) {
        return value;
    }
#endif

    errno = 0;
    char* parsedEnd = nullptr;
    value = std::strtod(begin, &parsedEnd);
    if (errno == 0 && parsedEnd == end) {
        return value;
    }

    throw std::runtime_error("invalid numeric value at line " + std::to_string(lineNumber) + " column " + columnName + ": " + text);
}

} // namespace

CsvReader::CsvReader(const std::string& path) : buffer_(1024 * 1024) {
    input_.rdbuf()->pubsetbuf(buffer_.data(), static_cast<std::streamsize>(buffer_.size()));
    input_.open(path);
    if (!input_) {
        throw std::runtime_error("failed to open input file: " + path);
    }
}

void CsvReader::validateHeader() {
    std::string line;
    if (!std::getline(input_, line)) {
        throw std::runtime_error("input CSV is empty; expected header");
    }
    ++lineNumber_;

    if (line != "timestamp,open,high,low,close,volume") {
        throw std::runtime_error("invalid CSV header; expected timestamp,open,high,low,close,volume");
    }
}

bool CsvReader::read(Candle& candle) {
    std::string line;
    if (!std::getline(input_, line)) {
        return false;
    }
    ++lineNumber_;

    if (line.empty()) {
        throw std::runtime_error("empty row at line " + std::to_string(lineNumber_));
    }

    const auto fields = splitCsvLine(line);
    if (fields.size() != 6) {
        throw std::runtime_error("invalid column count at line " + std::to_string(lineNumber_) + "; expected 6");
    }

    candle.timestamp = fields[0];
    candle.open = parseDouble(fields[1], lineNumber_, "open");
    candle.high = parseDouble(fields[2], lineNumber_, "high");
    candle.low = parseDouble(fields[3], lineNumber_, "low");
    candle.close = parseDouble(fields[4], lineNumber_, "close");
    candle.volume = parseDouble(fields[5], lineNumber_, "volume");
    return true;
}

std::size_t CsvReader::lineNumber() const {
    return lineNumber_;
}

} // namespace historical_refiner
