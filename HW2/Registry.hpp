
#pragma once

#include <cstddef>
#include <utility>
#include <vector>

#include "Errors.hpp"

template <typename T, int Cap>
class Registry {
private:
    std::vector<T> items_;

public:
    void Add(T item) {
        if (items_.size() >= Cap) {
        throw FleetError("registry full");
        }

        items_.push_back(std::move(item));
    }

    std::size_t Size() const {
        return items_.size();
    }

    T& operator[](std::size_t index) {
        return items_.at(index);
    }

    const T& operator[](std::size_t index) const {
        return items_.at(index);
    }
    void RemoveAt(std::size_t index) {
        if (index >= items_.size()) {
            throw FleetError("invalid index");
        }

        items_.erase(items_.begin() + index);
    }
};

template <typename Container, typename GetEnergy>
double SumEnergy(const Container& items, GetEnergy get_energy) {
    double total = 0.0;
    for (std::size_t i = 0; i < items.Size(); ++i) {
        total += get_energy(items[i]);
    }
    return total;
}
