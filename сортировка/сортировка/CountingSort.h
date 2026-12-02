#pragma once
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>
#include <vector>

#include "SortingExceptions.h"

namespace sorting_detail {
    inline constexpr std::uintmax_t kMaxCountingRange = 10'000'000;
}

template <typename T, typename KeyFunc>
void countingSort(T* data, std::size_t size, KeyFunc key) {
    if (data == nullptr) {
        if (size == 0) {
            return;
        }
        throw NullArrayException();
    }
    if (size < 2) {
        return;
    }

    using Key = std::decay_t<decltype(key(data[0]))>;

    if constexpr (!std::is_integral_v<Key>) {
        throw UnsupportedCountingKeyException();
    } else {
        Key minKey = key(data[0]);
        Key maxKey = minKey;
        for (std::size_t i = 1; i < size; ++i) {
            const Key current = key(data[i]);
            if (current < minKey) {
                minKey = current;
            }
            if (current > maxKey) {
                maxKey = current;
            }
        }

        const std::uintmax_t span =
            static_cast<std::uintmax_t>(static_cast<std::intmax_t>(maxKey) -
                                        static_cast<std::intmax_t>(minKey));
        const std::uintmax_t range = span + 1;
        if (range > sorting_detail::kMaxCountingRange) {
            throw CountingRangeTooLargeException();
        }

        std::vector<std::size_t> counts(static_cast<std::size_t>(range), 0);
        for (std::size_t i = 0; i < size; ++i) {
            const std::size_t index = static_cast<std::size_t>(
                static_cast<std::intmax_t>(key(data[i])) -
                static_cast<std::intmax_t>(minKey));
            ++counts[index];
        }
        for (std::size_t i = 1; i < counts.size(); ++i) {
            counts[i] += counts[i - 1];
        }

        std::vector<T> output(data, data + size);
        for (std::size_t i = size; i-- > 0;) {
            const std::size_t index = static_cast<std::size_t>(
                static_cast<std::intmax_t>(key(data[i])) -
                static_cast<std::intmax_t>(minKey));
            output[--counts[index]] = std::move(data[i]);
        }
        for (std::size_t i = 0; i < size; ++i) {
            data[i] = std::move(output[i]);
        }
    }
}

template <typename T>
void countingSort(T* data, std::size_t size) {
    countingSort(data, size, [](const T& value) { return value; });
}

template <typename T, typename KeyFunc>
void countingSort(std::vector<T>& data, KeyFunc key) {
    if (data.empty()) {
        return;
    }
    countingSort(data.data(), data.size(), key);
}

template <typename T>
void countingSort(std::vector<T>& data) {
    countingSort(data, [](const T& value) { return value; });
}
