#include <iostream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

// Сначала введите последовательность. Затем удалите и продублируйте элементы.
// Затем выведите полученную последовательность (каждый элемент по одному разу).
// Используйте в программе только один массив.
// Дана последовательность натуральных чисел {Aj}j=1...n (n<=10000).
// Удалить из последовательности простые числа,
// а среди оставшихся продублировать числа, равные кубу целого числа.

bool isPrime(long long num) {
    if (num < 2) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (long long d = 3; d <= num / d; d += 2)
        if (num % d == 0) return false;
    return true;
}

bool isPerfectCube(long long n) {
    if (n <= 0) return false;
    for (long long k = 1; k * k * k <= n; ++k)
        if (k * k * k == n) return true;
    return false;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    const int NMax = 10000;
    int n;
    std::cout << "Введи количество: ";
    std::cin >> n;
    if (n < 1 || n > NMax) { std::cerr << "Неверное n\n"; return 1; }

    int a[2 * NMax];
    for (int i = 0; i < n; ++i) std::cin >> a[i];

    // Шаг 1. Удаление простых — сдвиг влево
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (!isPrime(a[i])) {
            a[count++] = a[i];
        }
    }

    // Шаг 2. Дублирование кубов — идём справа налево,
    // чтобы не затереть элементы, которые ещё не обработали
    for (int i = count - 1; i >= 0; --i) {
        if (isPerfectCube(a[i])) {
            for (int k = count; k > i + 1; --k)
                a[k] = a[k - 1];
            a[i + 1] = a[i];
            ++count;
        }
    }

    // Шаг 3. Вывод
    for (int i = 0; i < count; ++i) std::cout << a[i] << " ";
    std::cout << "\n";
    return 0;
}