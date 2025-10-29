#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// --- ВАЖЛИВО: критерії повинні всюди збігатися з основним кодом! ---
bool IsPositive(int val) { return val > 0; }
bool NotDivBy3(int val) { return val % 3 != 0; }

int Count(const int* a, int size, bool (*criteria)(int), int i = 0) {
    if (i == size) return 0;
    return criteria(a[i]) + Count(a, size, criteria, i + 1);
}

int Sum(const int* a, int size, bool (*criteria)(int), int i = 0) {
    if (i == size) return 0;
    return (criteria(a[i]) ? a[i] : 0) + Sum(a, size, criteria, i + 1);
}

void Zero(int* a, int size, bool (*criteria)(int), int i = 0) {
    if (i < size) {
        if (criteria(a[i])) a[i] = 0;
        Zero(a, size, criteria, i + 1);
    }
}

namespace RecursionUnitTests
{
    TEST_CLASS(RecursionUnitTests)
    {
    public:
        TEST_METHOD(Test_IsPositive)
        {
            int a[] = { -8, 4, 3, 0, -1, 2 };
            int n = 6;
            // Count: 4, 3, 2
            Assert::AreEqual(3, Count(a, n, IsPositive));
            // Sum: 4+3+2 = 9
            Assert::AreEqual(9, Sum(a, n, IsPositive));
            int b[] = { -8, 4, 3, 0, -1, 2 };
            Zero(b, n, IsPositive);
            int expected[] = { -8, 0, 0, 0, -1, 0 };
            for (int i = 0; i < n; ++i)
                Assert::AreEqual(expected[i], b[i]);
        }

        TEST_METHOD(Test_NotDivBy3)
        {
            int a[] = { 3, 4, 6, 7, 9, 12, 13 };
            int n = 7;
            // Count: 4, 7, 13 (не кратні 3) - тобто 3 елементи
            Assert::AreEqual(3, Count(a, n, NotDivBy3)); // 4, 7, 13
            // Sum: 4+7+13 = 24
            Assert::AreEqual(24, Sum(a, n, NotDivBy3));
            int b[] = { 3, 4, 6, 7, 9, 12, 13 };
            Zero(b, n, NotDivBy3);
            int expected[] = { 3, 0, 6, 0, 9, 12, 0 };
            for (int i = 0; i < n; ++i)
                Assert::AreEqual(expected[i], b[i]);
        }
    };
}
