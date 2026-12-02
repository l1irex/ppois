#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "Windows.h"

#include "CountingSort.h"
#include "InsertionSort.h"
#include "SortingExceptions.h"
#include "Student.h"

namespace {

    template <typename Container>
    void printSequence(const std::string& title, const Container& values) {
        std::cout << title << ": ";
        if (values.empty()) {
            std::cout << "(пусто)";
        }
        else {
            for (const auto& value : values) {
                std::cout << value << ' ';
            }
        }
        std::cout << '\n';
    }

    template <typename T>
    void printArray(const std::string& title, const T* values, std::size_t size) {
        std::cout << title << ": ";
        if (size == 0) {
            std::cout << "(пусто)";
        }
        else {
            for (std::size_t i = 0; i < size; ++i) {
                std::cout << values[i] << ' ';
            }
        }
        std::cout << '\n';
    }

    std::vector<Student> sampleStudents() {
        return {
            Student(1, "Анна", 80),
            Student(2, "Борис", 60),
            Student(3, "Вера", 80),
            Student(4, "Глеб", 95),
            Student(5, "Дина", 60)
        };
    }

    void printMenu() {
        std::cout << "\n=== Сортировки: вариант 6 (вставками и подсчётом) ===\n"
            << " 1. Массив int: сортировка вставками\n"
            << " 2. vector<int>: сортировка подсчётом (с отрицательными)\n"
            << " 3. Ввести целые числа и отсортировать подсчётом\n"
            << " 4. vector<double>: сортировка вставками\n"
            << " 5. vector<std::string>: сортировка вставками\n"
            << " 6. vector<Student>: по баллам (подсчётом)\n"
            << " 7. vector<Student>: по имени (вставками, компаратор)\n"
            << " 8. Сравнение с std::sort и std::stable_sort\n"
            << " 9. Демонстрация исключений\n"
            << " 0. Выход\n"
            << "Выбор: ";
    }

} // namespace

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    bool running = true;
    while (running) {
        printMenu();
        int choice = 0;
        if (!(std::cin >> choice)) {
            break;
        }

        try {
            switch (choice) {
            case 1: {
                int values[] = { 5, -2, 9, 0, 5, 1, -7 };
                const std::size_t size = sizeof(values) / sizeof(values[0]);
                printArray("До", values, size);
                insertionSort(values, size);
                printArray("После", values, size);
                break;
            }
            case 2: {
                std::vector<int> values{ 4, -2, 7, 0, -2, 4, 1 };
                printSequence("До", values);
                countingSort(values);
                printSequence("После", values);
                break;
            }
            case 3: {
                std::cout << "Введите целые числа через пробел: ";
                std::string line;
                std::getline(std::cin >> std::ws, line);
                std::istringstream input(line);
                std::vector<int> values;
                int value = 0;
                while (input >> value) {
                    values.push_back(value);
                }
                if (values.empty()) {
                    throw SortingException("Не введено ни одного числа");
                }
                printSequence("До", values);
                countingSort(values);
                printSequence("После", values);
                break;
            }
            case 4: {
                std::vector<double> values{ 3.5, -1.25, 2.0, 0.0, 3.5 };
                printSequence("До", values);
                insertionSort(values);
                printSequence("После", values);
                break;
            }
            case 5: {
                std::vector<std::string> values{ "груша", "яблоко", "инжир", "банан" };
                printSequence("До", values);
                insertionSort(values);
                printSequence("После", values);
                break;
            }
            case 6: {
                std::vector<Student> students = sampleStudents();
                printSequence("До", students);
                countingSort(students, Student::scoreKey);
                printSequence("После", students);
                break;
            }
            case 7: {
                std::vector<Student> students = sampleStudents();
                printSequence("До", students);
                insertionSort(students, Student::byName);
                printSequence("После", students);
                break;
            }
            case 8: {
                std::vector<int> original{ 7, 2, 9, 2, -3, 0, 5 };
                std::vector<int> withInsertion = original;
                insertionSort(withInsertion);
                std::vector<int> withStdSort = original;
                std::sort(withStdSort.begin(), withStdSort.end());
                std::vector<int> withStableSort = original;
                std::stable_sort(withStableSort.begin(), withStableSort.end());

                printSequence("Исходный", original);
                printSequence("Вставками", withInsertion);
                printSequence("std::sort", withStdSort);
                printSequence("std::stable_sort", withStableSort);
                const bool same = withInsertion == withStdSort && withInsertion == withStableSort;
                std::cout << "Результаты совпадают: " << (same ? "да" : "нет") << '\n';
                break;
            }
            case 9: {
                try {
                    insertionSort(static_cast<int*>(nullptr), 3);
                }
                catch (const SortingException& ex) {
                    std::cout << "1) " << ex.what() << '\n';
                }
                try {
                    std::vector<int> values{ 0, 20'000'000 };
                    countingSort(values);
                }
                catch (const SortingException& ex) {
                    std::cout << "2) " << ex.what() << '\n';
                }
                try {
                    std::vector<double> values{ 2.5, 1.5 };
                    countingSort(values);
                }
                catch (const SortingException& ex) {
                    std::cout << "3) " << ex.what() << '\n';
                }
                break;
            }
            case 0: {
                running = false;
                break;
            }
            default:
                std::cout << "Неизвестная команда.\n";
            }
        }
        catch (const SortingException& ex) {
            std::cerr << "Ошибка сортировки: " << ex.what() << '\n';
        }
        catch (const std::exception& ex) {
            std::cerr << "Ошибка: " << ex.what() << '\n';
        }
    }

    std::cout << "Работа завершена.\n";
    return 0;
}
