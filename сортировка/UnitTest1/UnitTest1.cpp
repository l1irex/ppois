#include "pch.h"
#include "CppUnitTest.h"

#include <algorithm>
#include <cstdint>
#include <functional>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "CountingSort.h"
#include "InsertionSort.h"
#include "SortingExceptions.h"
#include "Student.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace SortingCppUnitTests
{
    struct StableItem {
        int key = 0;
        int order = 0;
    };

    template <typename Exception, typename Func>
    void ExpectExceptionWithMessage(Func func, const std::string& expectedMessage)
    {
        bool caught = false;
        try {
            func();
        }
        catch (const Exception& ex) {
            caught = true;
            Assert::AreEqual(expectedMessage, std::string(ex.what()));
        }
        Assert::IsTrue(caught, L"Expected exception was not thrown");
    }

    template <typename T>
    std::vector<T> MakeRandomVector(std::size_t size, T minValue, T maxValue, unsigned seed)
    {
        std::mt19937 generator(seed);
        std::uniform_int_distribution<int> distribution(
            static_cast<int>(minValue), static_cast<int>(maxValue));
        std::vector<T> values(size);
        for (auto& value : values) {
            value = static_cast<T>(distribution(generator));
        }
        return values;
    }

    TEST_CLASS(InsertionSortArrayTests)
    {
    public:
        TEST_METHOD(SortsUnsortedArrayAscending)
        {
            int values[] = { 5, -2, 9, 0, 5, 1 };
            insertionSort(values, 6);
            Assert::AreEqual(-2, values[0]);
            Assert::AreEqual(0, values[1]);
            Assert::AreEqual(1, values[2]);
            Assert::AreEqual(5, values[3]);
            Assert::AreEqual(5, values[4]);
            Assert::AreEqual(9, values[5]);
        }

        TEST_METHOD(SortsWithCustomDescendingComparator)
        {
            int descending[] = { 3, 1, 4, 1, 5 };
            insertionSort(descending, 5, [](int left, int right) { return left > right; });
            Assert::AreEqual(5, descending[0]);
            Assert::AreEqual(4, descending[1]);
            Assert::AreEqual(3, descending[2]);
            Assert::AreEqual(1, descending[3]);
            Assert::AreEqual(1, descending[4]);

            int ascending[] = { 3, 1, 4, 1, 5 };
            insertionSort(ascending, 5, std::greater<int>());
            Assert::AreEqual(5, ascending[0]);
            Assert::AreEqual(1, ascending[4]);
        }

        TEST_METHOD(KeepsAlreadySortedArrayUnchanged)
        {
            int values[] = { -10, -5, 0, 3, 8, 12 };
            insertionSort(values, 6);
            const int expected[] = { -10, -5, 0, 3, 8, 12 };
            for (int i = 0; i < 6; ++i) {
                Assert::AreEqual(expected[i], values[i]);
            }
        }

        TEST_METHOD(SortsReverseSortedArray)
        {
            int values[] = { 9, 8, 7, 6, 5, 4, 3, 2, 1 };
            insertionSort(values, 9);
            for (int i = 0; i < 9; ++i) {
                Assert::AreEqual(i + 1, values[i]);
            }
        }

        TEST_METHOD(HandlesAllEqualElements)
        {
            int values[] = { 7, 7, 7, 7, 7 };
            insertionSort(values, 5);
            for (int value : values) {
                Assert::AreEqual(7, value);
            }
        }

        TEST_METHOD(HandlesZeroOneAndTwoElements)
        {
            insertionSort(static_cast<int*>(nullptr), 0);

            int single[] = { 42 };
            insertionSort(single, 1);
            Assert::AreEqual(42, single[0]);

            int twoSorted[] = { 1, 2 };
            insertionSort(twoSorted, 2);
            Assert::AreEqual(1, twoSorted[0]);
            Assert::AreEqual(2, twoSorted[1]);

            int twoReverse[] = { 2, 1 };
            insertionSort(twoReverse, 2);
            Assert::AreEqual(1, twoReverse[0]);
            Assert::AreEqual(2, twoReverse[1]);
        }

        TEST_METHOD(ThrowsOnNullPointerWithNonZeroSize)
        {
            Assert::ExpectException<NullArrayException>([]() {
                insertionSort(static_cast<int*>(nullptr), 2);
            });
            ExpectExceptionWithMessage<NullArrayException>([]() {
                insertionSort(static_cast<int*>(nullptr), 7);
            }, "Array pointer is null");
        }

        TEST_METHOD(PreservesStabilityForEqualKeys)
        {
            StableItem items[] = { {2, 1}, {1, 2}, {2, 3}, {1, 4} };
            insertionSort(items, 4, [](const StableItem& left, const StableItem& right) {
                return left.key < right.key;
            });
            Assert::AreEqual(2, items[0].order);
            Assert::AreEqual(4, items[1].order);
            Assert::AreEqual(1, items[2].order);
            Assert::AreEqual(3, items[3].order);
        }

        TEST_METHOD(HandlesNegativePositiveAndCharValues)
        {
            int mixed[] = { -3, 15, -20, 0, 8, -1 };
            insertionSort(mixed, 6);
            Assert::AreEqual(-20, mixed[0]);
            Assert::AreEqual(-3, mixed[1]);
            Assert::AreEqual(-1, mixed[2]);
            Assert::AreEqual(0, mixed[3]);
            Assert::AreEqual(8, mixed[4]);
            Assert::AreEqual(15, mixed[5]);

            char letters[] = { 'd', 'a', 'c', 'b', 'a' };
            insertionSort(letters, 5);
            Assert::AreEqual('a', letters[0]);
            Assert::AreEqual('a', letters[1]);
            Assert::AreEqual('b', letters[2]);
            Assert::AreEqual('c', letters[3]);
            Assert::AreEqual('d', letters[4]);
        }

        TEST_METHOD(MatchesStdSortOnLargeArray)
        {
            std::vector<int> data = MakeRandomVector<int>(500, -250, 250, 12345u);
            std::vector<int> expected = data;
            std::sort(expected.begin(), expected.end());

            insertionSort(data.data(), data.size());
            Assert::IsTrue(data == expected);
        }
    };

    TEST_CLASS(InsertionSortVectorTests)
    {
    public:
        TEST_METHOD(SortsBuiltinTypes)
        {
            std::vector<int> ints{ 4, 2, 7, -1, 4 };
            insertionSort(ints);
            Assert::IsTrue(ints == (std::vector<int>{ -1, 2, 4, 4, 7 }));

            std::vector<double> reals{ 3.5, -1.25, 2.0, 0.0, 3.5 };
            insertionSort(reals);
            Assert::AreEqual(-1.25, reals.front(), 0.000001);
            Assert::AreEqual(3.5, reals.back(), 0.000001);

            std::vector<std::string> words{ "pear", "apple", "fig", "banana" };
            insertionSort(words);
            Assert::IsTrue(words == (std::vector<std::string>{ "apple", "banana", "fig", "pear" }));
        }

        TEST_METHOD(HandlesEmptyAndSingleVector)
        {
            std::vector<int> empty;
            insertionSort(empty);
            Assert::IsTrue(empty.empty());

            std::vector<std::string> single{ "only" };
            insertionSort(single);
            Assert::AreEqual(std::string("only"), single.front());
        }

        TEST_METHOD(UsesCustomComparatorAndStaysStable)
        {
            std::vector<std::string> words{ "bbb", "a", "cc", "dd", "e" };
            insertionSort(words, [](const std::string& left, const std::string& right) {
                return left.size() < right.size();
            });
            Assert::AreEqual(std::string("a"), words[0]);
            Assert::AreEqual(std::string("e"), words[1]);
            Assert::AreEqual(std::string("cc"), words[2]);
            Assert::AreEqual(std::string("dd"), words[3]);
            Assert::AreEqual(std::string("bbb"), words[4]);
        }

        TEST_METHOD(SortsStudentsWithAllComparators)
        {
            std::vector<Student> students{
                Student(3, "Cyril", 70),
                Student(1, "Anna", 90),
                Student(2, "Boris", 80)
            };

            insertionSort(students, Student::byName);
            Assert::AreEqual(std::string("Anna"), students[0].name);
            Assert::AreEqual(std::string("Boris"), students[1].name);
            Assert::AreEqual(std::string("Cyril"), students[2].name);

            insertionSort(students, Student::byIdDescending);
            Assert::AreEqual(3, students[0].id);
            Assert::AreEqual(2, students[1].id);
            Assert::AreEqual(1, students[2].id);

            insertionSort(students, Student::byScore);
            Assert::AreEqual(70, students[0].score);
            Assert::AreEqual(80, students[1].score);
            Assert::AreEqual(90, students[2].score);

            insertionSort(students);
            Assert::AreEqual(1, students[0].id);
            Assert::AreEqual(3, students[2].id);
        }

        TEST_METHOD(MatchesStdStableSortOnLargeVector)
        {
            std::vector<Student> students;
            students.reserve(300);
            for (int i = 0; i < 300; ++i) {
                students.emplace_back(i + 1, "Student" + std::to_string(i + 1), (i * 7) % 11);
            }
            std::vector<Student> expected = students;
            std::stable_sort(expected.begin(), expected.end(), Student::byScore);

            insertionSort(students, Student::byScore);
            Assert::IsTrue(students == expected);
        }
    };

    TEST_CLASS(CountingSortTests)
    {
    public:
        TEST_METHOD(SortsIntegersWithNegatives)
        {
            std::vector<int> values{ 4, -2, 7, 0, -2, 4, 1 };
            countingSort(values);
            Assert::IsTrue(values == (std::vector<int>{ -2, -2, 0, 1, 4, 4, 7 }));
        }

        TEST_METHOD(SortsRawArray)
        {
            int data[] = { 3, 1, 2, 3, -1 };
            countingSort(data, 5);
            Assert::AreEqual(-1, data[0]);
            Assert::AreEqual(1, data[1]);
            Assert::AreEqual(2, data[2]);
            Assert::AreEqual(3, data[3]);
            Assert::AreEqual(3, data[4]);
        }

        TEST_METHOD(SortsVariousIntegralTypes)
        {
            std::vector<long long> longs{ 2LL, -1LL, 2LL, 0LL };
            countingSort(longs);
            Assert::IsTrue(longs == (std::vector<long long>{ -1LL, 0LL, 2LL, 2LL }));

            std::vector<short> shorts{ -3, 5, -3, 0 };
            countingSort(shorts);
            Assert::IsTrue(shorts == (std::vector<short>{ -3, -3, 0, 5 }));

            std::vector<unsigned int> unsigneds{ 3u, 0u, 3u, 1u, 0u };
            countingSort(unsigneds);
            Assert::IsTrue(unsigneds == (std::vector<unsigned int>{ 0u, 0u, 1u, 3u, 3u }));

            std::vector<char> letters{ 'd', 'a', 'c', 'b', 'a' };
            countingSort(letters);
            Assert::IsTrue(letters == (std::vector<char>{ 'a', 'a', 'b', 'c', 'd' }));
        }

        TEST_METHOD(SortsWithExplicitKeyFunction)
        {
            std::vector<int> values{ 10, 20, 5 };
            countingSort(values, [](const int& value) { return value; });
            Assert::IsTrue(values == (std::vector<int>{ 5, 10, 20 }));

            std::vector<int> negative{ -1, -10, -5 };
            countingSort(negative, [](const int& value) { return value; });
            Assert::IsTrue(negative == (std::vector<int>{ -10, -5, -1 }));
        }

        TEST_METHOD(HandlesEmptySingleAndAllEqual)
        {
            std::vector<int> empty;
            countingSort(empty);
            Assert::IsTrue(empty.empty());

            countingSort(static_cast<int*>(nullptr), 0);

            std::vector<int> single{ 9 };
            countingSort(single);
            Assert::AreEqual(1, static_cast<int>(single.size()));
            Assert::AreEqual(9, single[0]);

            std::vector<int> singleNegative{ -7 };
            countingSort(singleNegative);
            Assert::AreEqual(-7, singleNegative[0]);

            std::vector<int> allEqual{ 5, 5, 5, 5, 5 };
            countingSort(allEqual);
            Assert::IsTrue(allEqual == std::vector<int>(5, 5));
        }

        TEST_METHOD(KeepsAlreadySortedAndReverseSorted)
        {
            std::vector<int> sorted{ -4, -2, 0, 3, 3, 9 };
            countingSort(sorted);
            Assert::IsTrue(sorted == (std::vector<int>{ -4, -2, 0, 3, 3, 9 }));

            std::vector<int> reversed{ 9, 5, 2, 0, -3 };
            countingSort(reversed);
            Assert::IsTrue(reversed == (std::vector<int>{ -3, 0, 2, 5, 9 }));
        }

        TEST_METHOD(ThrowsOnNullPointerWithNonZeroSize)
        {
            Assert::ExpectException<NullArrayException>([]() {
                countingSort(static_cast<int*>(nullptr), 4);
            });
            ExpectExceptionWithMessage<NullArrayException>([]() {
                countingSort(static_cast<int*>(nullptr), 1);
            }, "Array pointer is null");
        }

        TEST_METHOD(ThrowsWhenKeyRangeTooLarge)
        {
            Assert::ExpectException<CountingRangeTooLargeException>([]() {
                std::vector<int> huge{ 0, 20'000'000 };
                countingSort(huge);
            });
            Assert::ExpectException<CountingRangeTooLargeException>([]() {
                std::vector<int> huge{ -10'000'000, 10'000'000 };
                countingSort(huge);
            });
        }

        TEST_METHOD(ThrowsWhenKeyIsNotIntegral)
        {
            Assert::ExpectException<UnsupportedCountingKeyException>([]() {
                std::vector<double> reals{ 2.5, 1.5 };
                countingSort(reals);
            });

            Assert::ExpectException<UnsupportedCountingKeyException>([]() {
                std::vector<Student> students{ Student(1, "Anna", 80), Student(2, "Boris", 70) };
                countingSort(students, [](const Student&) { return 1.5; });
            });
        }

        TEST_METHOD(CustomKeySortIsStable)
        {
            std::vector<Student> students{
                Student(1, "Anna", 80),
                Student(2, "Boris", 60),
                Student(3, "Cyril", 80),
                Student(4, "Dina", 60),
                Student(5, "Egor", 80)
            };
            countingSort(students, Student::scoreKey);
            Assert::AreEqual(2, students[0].id);
            Assert::AreEqual(4, students[1].id);
            Assert::AreEqual(1, students[2].id);
            Assert::AreEqual(3, students[3].id);
            Assert::AreEqual(5, students[4].id);
        }

        TEST_METHOD(SortsRawArrayOfStudents)
        {
            Student students[] = {
                Student(1, "Anna", 80),
                Student(2, "Boris", 60),
                Student(3, "Cyril", 80)
            };
            countingSort(students, 3, Student::scoreKey);
            Assert::AreEqual(2, students[0].id);
            Assert::AreEqual(1, students[1].id);
            Assert::AreEqual(3, students[2].id);
        }

        TEST_METHOD(MatchesStdStableSortOnLargeVector)
        {
            std::vector<int> data = MakeRandomVector<int>(500, -100, 100, 987u);
            std::vector<int> expected = data;
            std::stable_sort(expected.begin(), expected.end());

            countingSort(data);
            Assert::IsTrue(data == expected);
        }
    };

    TEST_CLASS(StudentTests)
    {
    public:
        TEST_METHOD(DefaultConstructorInitialisesMembers)
        {
            Student student;
            Assert::AreEqual(0, student.id);
            Assert::AreEqual(0, student.score);
            Assert::IsTrue(student.name.empty());
        }

        TEST_METHOD(ComparisonOperators)
        {
            Student first(1, "Anna", 90);
            Student second(2, "Boris", 80);

            Assert::IsTrue(first < second);
            Assert::IsFalse(second < first);
            Assert::IsFalse(first < first);

            Assert::IsTrue(first != second);
            Assert::IsFalse(first != first);
            Assert::IsTrue(first == Student(1, "Anna", 90));
            Assert::IsFalse(first == second);
            Assert::IsFalse(first == Student(1, "Anna", 91));
            Assert::IsFalse(first == Student(1, "Anya", 90));
        }

        TEST_METHOD(StaticComparators)
        {
            Student first(1, "Anna", 90);
            Student second(2, "Boris", 80);

            Assert::IsFalse(Student::byScore(first, second));
            Assert::IsTrue(Student::byScore(second, first));
            Assert::IsFalse(Student::byName(second, first));
            Assert::IsTrue(Student::byName(first, second));
            Assert::IsTrue(Student::byIdDescending(second, first));
            Assert::IsFalse(Student::byIdDescending(first, second));
            Assert::AreEqual(90, Student::scoreKey(first));
        }

        TEST_METHOD(StreamOutputFormat)
        {
            Student first(1, "Anna", 90);
            std::ostringstream stream;
            stream << first;
            Assert::AreEqual(std::string("[1] Anna : 90"), stream.str());

            Student negative(-3, "Empty", -5);
            std::ostringstream negativeStream;
            negativeStream << negative;
            Assert::AreEqual(std::string("[-3] Empty : -5"), negativeStream.str());
        }
    };

    TEST_CLASS(ExceptionTests)
    {
    public:
        TEST_METHOD(DefaultMessages)
        {
            NullArrayException nullError;
            Assert::AreEqual(std::string("Array pointer is null"), std::string(nullError.what()));

            CountingRangeTooLargeException rangeError;
            Assert::AreEqual(std::string("Key range is too large for counting sort"),
                std::string(rangeError.what()));

            UnsupportedCountingKeyException keyError;
            Assert::AreEqual(std::string("Counting sort requires an integral key"),
                std::string(keyError.what()));
        }

        TEST_METHOD(CustomMessages)
        {
            NullArrayException nullError("custom null");
            Assert::AreEqual(std::string("custom null"), std::string(nullError.what()));

            CountingRangeTooLargeException rangeError("custom range");
            Assert::AreEqual(std::string("custom range"), std::string(rangeError.what()));

            UnsupportedCountingKeyException keyError("custom key");
            Assert::AreEqual(std::string("custom key"), std::string(keyError.what()));

            SortingException custom("custom");
            Assert::AreEqual(std::string("custom"), std::string(custom.what()));
        }

        TEST_METHOD(InheritanceHierarchy)
        {
            NullArrayException nullError;
            CountingRangeTooLargeException rangeError;
            UnsupportedCountingKeyException keyError;

            Assert::IsTrue(dynamic_cast<const SortingException*>(&nullError) != nullptr);
            Assert::IsTrue(dynamic_cast<const SortingException*>(&rangeError) != nullptr);
            Assert::IsTrue(dynamic_cast<const SortingException*>(&keyError) != nullptr);
            Assert::IsTrue(dynamic_cast<const std::exception*>(&nullError) != nullptr);

            bool caughtAsBase = false;
            try {
                throw NullArrayException();
            }
            catch (const SortingException&) {
                caughtAsBase = true;
            }
            Assert::IsTrue(caughtAsBase);
        }
    };
}
