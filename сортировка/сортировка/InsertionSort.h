#pragma once
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

#include "SortingExceptions.h"

template <typename T, typename Compare>
void insertionSort(T* data, std::size_t size, Compare comp) {
    if (data == nullptr) {
        if (size == 0) {
            return;
        }
        throw NullArrayException();
    }

    for (std::size_t i = 1; i < size; ++i) {
        T key = std::move(data[i]);
        std::size_t j = i;
        while (j > 0 && comp(key, data[j - 1])) {
            data[j] = std::move(data[j - 1]);
            --j;
        }
        data[j] = std::move(key);
    }
}

template <typename T>
void insertionSort(T* data, std::size_t size) {
    insertionSort(data, size, std::less<T>());
}

template <typename T, typename Compare>
void insertionSort(std::vector<T>& data, Compare comp) {
    if (data.empty()) {
        return;
    }
    insertionSort(data.data(), data.size(), comp);
}

template <typename T>
void insertionSort(std::vector<T>& data) {
    insertionSort(data, std::less<T>());
}
