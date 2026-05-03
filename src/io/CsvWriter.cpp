#include "io/CsvWriter.hpp"

#include <iomanip>
#include <stdexcept>

namespace historical_refiner {

namespace {

void writeDouble(std::ostream& output, double value) {
    output << std::setprecision(15) << value;
}

} // namespace

CsvWriter::CsvWriter(const std::string& path) : buffer_(1024 * 1024) {
    output_.rdbuf()->pubsetbuf(buffer_.data(), static_cast<std::streamsize>(buffer_.size()));
    output_.open(path);
    if (!output_) {
        throw std::runtime_error("failed to open output file: " + path);
    }
}

void CsvWriter::writeHeader(const std::vector<std::string>& indicatorColumns) {
    output_ << "timestamp,open,high,low,close,volume";
    for (const auto& column : indicatorColumns) {
        output_ << ',' << column;
    }
    output_ << '\n';

    if (!output_) {
        throw std::runtime_error("failed to write CSV header");
    }
}

void CsvWriter::writeRow(const Candle& candle, const std::vector<std::optional<double>>& indicatorValues) {
    output_ << candle.timestamp << ',';
    writeDouble(output_, candle.open);
    output_ << ',';
    writeDouble(output_, candle.high);
    output_ << ',';
    writeDouble(output_, candle.low);
    output_ << ',';
    writeDouble(output_, candle.close);
    output_ << ',';
    writeDouble(output_, candle.volume);

    for (const auto& value : indicatorValues) {
        output_ << ',';
        if (value) {
            writeDouble(output_, *value);
        }
    }
    output_ << '\n';

    if (!output_) {
        throw std::runtime_error("failed to write CSV row");
    }
}

} // namespace historical_refiner
