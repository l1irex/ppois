#pragma once

#include <ostream>
#include <string>
#include <utility>

// Пользовательский тип вершины: демонстрирует обобщённость DirectedGraph<T>.
class City {
public:
    std::string name;
    int population = 0;

    City() = default;
    City(std::string nameValue, int populationValue)
        : name(std::move(nameValue)), population(populationValue) {}

    bool operator==(const City& other) const { return name == other.name; }
    bool operator!=(const City& other) const { return !(*this == other); }
    bool operator<(const City& other) const { return name < other.name; }
    bool operator>(const City& other) const { return other < *this; }
    bool operator<=(const City& other) const { return !(other < *this); }
    bool operator>=(const City& other) const { return !(*this < other); }
};

inline std::ostream& operator<<(std::ostream& out, const City& city) {
    return out << city.name << '(' << city.population << ')';
}
