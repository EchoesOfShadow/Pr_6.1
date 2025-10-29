#include <iostream>
#include <iomanip>
#include <ctime>
#include <locale>
#include <windows.h>
using namespace std;

// Рекурсивна генерація масиву
void Create(int* a, int size, int Low, int High, int i = 0) {
    if (i < size) {
        a[i] = Low + rand() % (High - Low + 1);
        Create(a, size, Low, High, i + 1);
    }
}

// Рекурсивний вивід масиву
void Print(const int* a, int size, int i = 0) {
    if (i < size) {
        cout << setw(4) << a[i];
        Print(a, size, i + 1);
    }
    else cout << endl;
}

// Критерій: додатні
bool IsPositive(int val) { return val > 0; }

// Критерій: не кратні 3
bool NotDivBy3(int val) { return val % 3 != 0; }

// Підрахунок кількості за критерієм
int Count(const int* a, int size, bool (*criteria)(int), int i = 0) {
    if (i == size) return 0;
    return criteria(a[i]) + Count(a, size, criteria, i + 1);
}

// Сума за критерієм
int Sum(const int* a, int size, bool (*criteria)(int), int i = 0) {
    if (i == size) return 0;
    return (criteria(a[i]) ? a[i] : 0) + Sum(a, size, criteria, i + 1);
}

// Заміна нулями за критерієм
void Zero(int* a, int size, bool (*criteria)(int), int i = 0) {
    if (i < size) {
        if (criteria(a[i])) a[i] = 0;
        Zero(a, size, criteria, i + 1);
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    srand((unsigned)time(NULL));
    const int n = 22;
    int a[n];
    Create(a, n, -10, 35);
    cout << "Початковий масив:\n"; Print(a, n);

    // --- 1. Додатні ---
    int posCount = Count(a, n, IsPositive);
    int posSum = Sum(a, n, IsPositive);

    // Створимо копію масиву для модифікації
    int b[n];
    for (int i = 0; i < n; ++i) b[i] = a[i];
    Zero(b, n, IsPositive);

    cout << "\nКількість додатних: " << posCount << endl;
    cout << "Сума додатних: " << posSum << endl;
    cout << "Масив після заміни додатних:\n";
    Print(b, n);

    // --- 2. Не кратні 3 ---
    int not3Count = Count(a, n, NotDivBy3);
    int not3Sum = Sum(a, n, NotDivBy3);

    for (int i = 0; i < n; ++i) b[i] = a[i];
    Zero(b, n, NotDivBy3);

    cout << "\nКількість не кратних 3: " << not3Count << endl;
    cout << "Сума не кратних 3: " << not3Sum << endl;
    cout << "Масив після заміни не кратних 3:\n";
    Print(b, n);

    return 0;
}
