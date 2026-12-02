#pragma once
#include <ostream>
#include <string>
#include <utility>

class Student {
public:
    int id = 0;
    std::string name;
    int score = 0;

    Student() = default;
    Student(int idValue, std::string nameValue, int scoreValue)
        : id(idValue), name(std::move(nameValue)), score(scoreValue) {}

    bool operator<(const Student& other) const { return id < other.id; }
    bool operator==(const Student& other) const {
        return id == other.id && name == other.name && score == other.score;
    }
    bool operator!=(const Student& other) const { return !(*this == other); }

    static bool byScore(const Student& left, const Student& right) {
        return left.score < right.score;
    }
    static bool byName(const Student& left, const Student& right) {
        return left.name < right.name;
    }
    static bool byIdDescending(const Student& left, const Student& right) {
        return left.id > right.id;
    }
    static int scoreKey(const Student& student) {
        return student.score;
    }
};

inline std::ostream& operator<<(std::ostream& out, const Student& student) {
    return out << '[' << student.id << "] " << student.name << " : " << student.score;
}
