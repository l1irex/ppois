#ifdef NDEBUG
#undef NDEBUG
#endif

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "CountingSort.h"
#include "InsertionSort.h"
#include "SortingExceptions.h"
#include "Student.h"

namespace {

    template <typename Exception, typename Func>
    void expectThrow(Func func) {
        bool threw = false;
        try {
            func();
        }
        catch (const Exception&) {
            threw = true;
        }
        catch (...) {
            assert(false && "unexpected exception type");
        }
        assert(threw);
    }

    template <typename Exception, typename Func>
    void expectThrowWithMessage(Func func, const std::string& expectedMessage) {
        bool threw = false;
        try {
            func();
        }
        catch (const Exception& ex) {
            threw = true;
            assert(std::string(ex.what()) == expectedMessage);
        }
        assert(threw);
    }

    struct StableItem {
        int key = 0;
        int order = 0;
    };

    template <typename T>
    std::vector<T> makeRandomVector(std::size_t size, T minValue, T maxValue, unsigned seed) {
        std::mt19937 generator(seed);
        std::uniform_int_distribution<int> distribution(
            static_cast<int>(minValue), static_cast<int>(maxValue));
        std::vector<T> values(size);
        for (auto& value : values) {
            value = static_cast<T>(distribution(generator));
        }
        return values;
    }

    void testInsertionSortArray() {
        int values[] = { 5, -2, 9, 0, 5, 1 };
        insertionSort(values, 6);
        assert((std::vector<int>(values, values + 6) == std::vector<int>{-2, 0, 1, 5, 5, 9}));

        int descending[] = { 3, 1, 4, 1, 5 };
        insertionSort(descending, 5, [](int left, int right) { return left > right; });
        assert((std::vector<int>(descending, descending + 5) == std::vector<int>{5, 4, 3, 1, 1}));

        int greater[] = { 3, 1, 4, 1, 5 };
        insertionSort(greater, 5, std::greater<int>());
        assert((std::vector<int>(greater, greater + 5) == std::vector<int>{5, 4, 3, 1, 1}));

        int alreadySorted[] = { -10, -5, 0, 3, 8, 12 };
        insertionSort(alreadySorted, 6);
        assert((std::vector<int>(alreadySorted, alreadySorted + 6) ==
            std::vector<int>{-10, -5, 0, 3, 8, 12}));

        int reversed[] = { 9, 8, 7, 6, 5, 4, 3, 2, 1 };
        insertionSort(reversed, 9);
        assert((std::vector<int>(reversed, reversed + 9) ==
            std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9}));

        int allEqual[] = { 7, 7, 7, 7, 7 };
        insertionSort(allEqual, 5);
        assert((std::vector<int>(allEqual, allEqual + 5) == std::vector<int>(5, 7)));

        insertionSort(static_cast<int*>(nullptr), 0);

        int single[] = { 42 };
        insertionSort(single, 1);
        assert(single[0] == 42);

        int sortedPair[] = { 1, 2 };
        insertionSort(sortedPair, 2);
        assert(sortedPair[0] == 1 && sortedPair[1] == 2);

        int reversedPair[] = { 2, 1 };
        insertionSort(reversedPair, 2);
        assert(reversedPair[0] == 1 && reversedPair[1] == 2);

        expectThrow<NullArrayException>([]() {
            insertionSort(static_cast<int*>(nullptr), 2);
        });
        expectThrowWithMessage<NullArrayException>([]() {
            insertionSort(static_cast<int*>(nullptr), 7);
        }, "Array pointer is null");

        StableItem items[] = { {2, 1}, {1, 2}, {2, 3}, {1, 4} };
        insertionSort(items, 4, [](const StableItem& left, const StableItem& right) {
            return left.key < right.key;
        });
        assert(items[0].order == 2);
        assert(items[1].order == 4);
        assert(items[2].order == 1);
        assert(items[3].order == 3);

        int mixed[] = { -3, 15, -20, 0, 8, -1 };
        insertionSort(mixed, 6);
        assert((std::vector<int>(mixed, mixed + 6) == std::vector<int>{-20, -3, -1, 0, 8, 15}));

        char letters[] = { 'd', 'a', 'c', 'b', 'a' };
        insertionSort(letters, 5);
        assert((std::vector<char>(letters, letters + 5) == std::vector<char>{'a', 'a', 'b', 'c', 'd'}));

        std::vector<int> large = makeRandomVector<int>(500, -250, 250, 12345u);
        std::vector<int> expected = large;
        std::sort(expected.begin(), expected.end());
        insertionSort(large.data(), large.size());
        assert(large == expected);
    }

    void testInsertionSortVector() {
        std::vector<int> ints{ 4, 2, 7, -1, 4 };
        insertionSort(ints);
        assert((ints == std::vector<int>{-1, 2, 4, 4, 7}));

        std::vector<double> reals{ 3.5, -1.25, 2.0, 0.0, 3.5 };
        insertionSort(reals);
        assert(reals.front() == -1.25);
        assert(reals.back() == 3.5);

        std::vector<std::string> words{ "pear", "apple", "fig", "banana" };
        insertionSort(words);
        assert((words == std::vector<std::string>{"apple", "banana", "fig", "pear"}));

        std::vector<int> empty;
        insertionSort(empty);
        assert(empty.empty());

        std::vector<std::string> single{ "only" };
        insertionSort(single);
        assert(single.front() == "only" && single.size() == 1);

        std::vector<std::string> byLength{ "bbb", "a", "cc", "dd", "e" };
        insertionSort(byLength, [](const std::string& left, const std::string& right) {
            return left.size() < right.size();
        });
        assert((byLength == std::vector<std::string>{"a", "e", "cc", "dd", "bbb"}));

        std::vector<Student> students{
            Student(3, "Cyril", 70),
            Student(1, "Anna", 90),
            Student(2, "Boris", 80)
        };
        insertionSort(students, Student::byName);
        assert(students[0].name == "Anna");
        assert(students[1].name == "Boris");
        assert(students[2].name == "Cyril");

        insertionSort(students, Student::byIdDescending);
        assert(students[0].id == 3);
        assert(students[1].id == 2);
        assert(students[2].id == 1);

        insertionSort(students, Student::byScore);
        assert(students[0].score == 70);
        assert(students[1].score == 80);
        assert(students[2].score == 90);

        insertionSort(students);
        assert(students[0].id == 1);
        assert(students[2].id == 3);

        std::vector<Student> many;
        many.reserve(300);
        for (int i = 0; i < 300; ++i) {
            many.emplace_back(i + 1, "Student" + std::to_string(i + 1), (i * 7) % 11);
        }
        std::vector<Student> stableExpected = many;
        std::stable_sort(stableExpected.begin(), stableExpected.end(), Student::byScore);
        insertionSort(many, Student::byScore);
        assert(many == stableExpected);
    }

    void testCountingSortIntegral() {
        std::vector<int> values{ 4, -2, 7, 0, -2, 4, 1 };
        countingSort(values);
        assert((values == std::vector<int>{-2, -2, 0, 1, 4, 4, 7}));

        int data[] = { 3, 1, 2, 3, -1 };
        countingSort(data, 5);
        assert((std::vector<int>(data, data + 5) == std::vector<int>{-1, 1, 2, 3, 3}));

        std::vector<long long> longs{ 2LL, -1LL, 2LL, 0LL };
        countingSort(longs);
        assert((longs == std::vector<long long>{-1LL, 0LL, 2LL, 2LL}));

        std::vector<short> shorts{ -3, 5, -3, 0 };
        countingSort(shorts);
        assert((shorts == std::vector<short>{-3, -3, 0, 5}));

        std::vector<unsigned int> unsigneds{ 3u, 0u, 3u, 1u, 0u };
        countingSort(unsigneds);
        assert((unsigneds == std::vector<unsigned int>{0u, 0u, 1u, 3u, 3u}));

        std::vector<char> letters{ 'd', 'a', 'c', 'b', 'a' };
        countingSort(letters);
        assert((letters == std::vector<char>{'a', 'a', 'b', 'c', 'd'}));

        std::vector<int> withKey{ 10, 20, 5 };
        countingSort(withKey, [](const int& value) { return value; });
        assert((withKey == std::vector<int>{5, 10, 20}));

        std::vector<int> negativeKey{ -1, -10, -5 };
        countingSort(negativeKey, [](const int& value) { return value; });
        assert((negativeKey == std::vector<int>{-10, -5, -1}));

        std::vector<int> single{ 9 };
        countingSort(single);
        assert(single.size() == 1);
        assert(single[0] == 9);

        std::vector<int> singleNegative{ -7 };
        countingSort(singleNegative);
        assert(singleNegative[0] == -7);

        std::vector<int> empty;
        countingSort(empty);
        assert(empty.empty());

        countingSort(static_cast<int*>(nullptr), 0);

        std::vector<int> allEqual{ 5, 5, 5, 5, 5 };
        countingSort(allEqual);
        assert(allEqual == std::vector<int>(5, 5));

        std::vector<int> sorted{ -4, -2, 0, 3, 3, 9 };
        countingSort(sorted);
        assert((sorted == std::vector<int>{-4, -2, 0, 3, 3, 9}));

        std::vector<int> reversed{ 9, 5, 2, 0, -3 };
        countingSort(reversed);
        assert((reversed == std::vector<int>{-3, 0, 2, 5, 9}));

        std::vector<int> large = makeRandomVector<int>(500, -100, 100, 987u);
        std::vector<int> expected = large;
        std::stable_sort(expected.begin(), expected.end());
        countingSort(large);
        assert(large == expected);
    }

    void testCountingSortExceptions() {
        expectThrow<NullArrayException>([]() {
            countingSort(static_cast<int*>(nullptr), 4);
        });
        expectThrowWithMessage<NullArrayException>([]() {
            countingSort(static_cast<int*>(nullptr), 1);
        }, "Array pointer is null");

        expectThrow<CountingRangeTooLargeException>([]() {
            std::vector<int> huge{ 0, 20'000'000 };
            countingSort(huge);
        });
        expectThrow<CountingRangeTooLargeException>([]() {
            std::vector<int> huge{ -10'000'000, 10'000'000 };
            countingSort(huge);
        });

        expectThrow<UnsupportedCountingKeyException>([]() {
            std::vector<double> reals{ 2.5, 1.5 };
            countingSort(reals);
        });
        expectThrow<UnsupportedCountingKeyException>([]() {
            std::vector<Student> students{ Student(1, "Anna", 80), Student(2, "Boris", 70) };
            countingSort(students, [](const Student&) { return 1.5; });
        });
    }

    void testCountingSortCustom() {
        std::vector<Student> students{
            Student(1, "Anna", 80),
            Student(2, "Boris", 60),
            Student(3, "Cyril", 80),
            Student(4, "Dina", 60),
            Student(5, "Egor", 80)
        };
        countingSort(students, Student::scoreKey);
        assert(students[0].score == 60 && students[0].id == 2);
        assert(students[1].score == 60 && students[1].id == 4);
        assert(students[2].score == 80 && students[2].id == 1);
        assert(students[3].score == 80 && students[3].id == 3);
        assert(students[4].score == 80 && students[4].id == 5);

        Student raw[] = {
            Student(1, "Anna", 80),
            Student(2, "Boris", 60),
            Student(3, "Cyril", 80)
        };
        countingSort(raw, 3, Student::scoreKey);
        assert(raw[0].id == 2);
        assert(raw[1].id == 1);
        assert(raw[2].id == 3);

        int singleScores[] = { 55 };
        countingSort(singleScores, 1);
        assert(singleScores[0] == 55);
    }

    void testStudentClass() {
        Student empty;
        assert(empty.id == 0);
        assert(empty.score == 0);
        assert(empty.name.empty());

        Student first(1, "Anna", 90);
        Student second(2, "Boris", 80);
        assert(first < second);
        assert(!(second < first));
        assert(!(first < first));
        assert(first != second);
        assert(!(first != first));
        assert(first == Student(1, "Anna", 90));
        assert(!(first == second));
        assert(!(first == Student(1, "Anna", 91)));
        assert(!(first == Student(1, "Anya", 90)));

        assert(!Student::byScore(first, second));
        assert(Student::byScore(second, first));
        assert(!Student::byName(second, first));
        assert(Student::byName(first, second));
        assert(Student::byIdDescending(second, first));
        assert(!Student::byIdDescending(first, second));
        assert(Student::scoreKey(first) == 90);

        std::ostringstream stream;
        stream << first;
        assert(stream.str() == "[1] Anna : 90");

        std::ostringstream negativeStream;
        negativeStream << Student(-3, "Empty", -5);
        assert(negativeStream.str() == "[-3] Empty : -5");
    }

    void testExceptions() {
        NullArrayException nullError;
        assert(std::string(nullError.what()) == "Array pointer is null");

        CountingRangeTooLargeException rangeErrorDefault;
        assert(std::string(rangeErrorDefault.what()) ==
            "Key range is too large for counting sort");

        UnsupportedCountingKeyException keyErrorDefault;
        assert(std::string(keyErrorDefault.what()) ==
            "Counting sort requires an integral key");

        CountingRangeTooLargeException rangeError("custom range");
        assert(std::string(rangeError.what()) == "custom range");

        UnsupportedCountingKeyException keyError("custom key");
        assert(std::string(keyError.what()) == "custom key");

        SortingException custom("custom");
        assert(std::string(custom.what()) == "custom");

        assert(dynamic_cast<const SortingException*>(&nullError) != nullptr);
        assert(dynamic_cast<const std::exception*>(&rangeErrorDefault) != nullptr);

        bool caughtAsBase = false;
        try {
            throw NullArrayException();
        }
        catch (const SortingException&) {
            caughtAsBase = true;
        }
        assert(caughtAsBase);
    }

}

int main() {
    testInsertionSortArray();
    testInsertionSortVector();
    testCountingSortIntegral();
    testCountingSortExceptions();
    testCountingSortCustom();
    testStudentClass();
    testExceptions();

    std::cout << "All unit tests passed successfully!\n";
    return 0;
}
