#pragma once

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

namespace historical_refiner {

template <typename T>
class RollingWindow {
public:
    explicit RollingWindow(std::size_t capacity) : values_(capacity), capacity_(capacity) {
        if (capacity_ == 0) {
            throw std::invalid_argument("rolling window capacity must be greater than zero");
        }
    }

    std::optional<T> push(const T& value) {
        std::optional<T> evicted;
        if (count_ == capacity_) {
            evicted = values_[start_];
            values_[start_] = value;
            start_ = (start_ + 1) % capacity_;
        } else {
            values_[(start_ + count_) % capacity_] = value;
            ++count_;
        }
        return evicted;
    }

    const T& front() const {
        if (count_ == 0) {
            throw std::out_of_range("rolling window is empty");
        }
        return values_[start_];
    }

    const T& at(std::size_t index) const {
        if (index >= count_) {
            throw std::out_of_range("rolling window index out of range");
        }
        return values_[(start_ + index) % capacity_];
    }

    std::size_t size() const {
        return count_;
    }

    std::size_t capacity() const {
        return capacity_;
    }

    bool full() const {
        return count_ == capacity_;
    }

private:
    std::vector<T> values_;
    std::size_t capacity_;
    std::size_t start_ = 0;
    std::size_t count_ = 0;
};

} // namespace historical_refiner
