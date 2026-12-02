#pragma once
#include <exception>
#include <string>

class SortingException : public std::exception {
protected:
    std::string message;
public:
    explicit SortingException(const std::string& text) : message(text) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class NullArrayException : public SortingException {
public:
    explicit NullArrayException(const std::string& text = "Array pointer is null")
        : SortingException(text) {}
};

class CountingRangeTooLargeException : public SortingException {
public:
    explicit CountingRangeTooLargeException(const std::string& text = "Key range is too large for counting sort")
        : SortingException(text) {}
};

class UnsupportedCountingKeyException : public SortingException {
public:
    explicit UnsupportedCountingKeyException(const std::string& text = "Counting sort requires an integral key")
        : SortingException(text) {}
};
