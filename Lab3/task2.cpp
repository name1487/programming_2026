#include <iostream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

// Ввести последовательность натуральных чисел {Aj}j=1...n (n<=1000).
// Упорядочить последовательность по неубыванию суммы цифр числа,
// числа с одинаковыми суммами цифр дополнительно упорядочить
// по неубыванию произведения цифр числа,
// числа с одинаковыми суммами цифр и одинаковыми произведениями цифр
// дополнительно упорядочить по неубыванию самого числа.

int digitSum(int x) {
    int s = 0;
    while (x > 0) { s += x % 10; x /= 10; }
    return s;
}

int digitProd(int x) {
    int p = 1;
    while (x > 0) { p *= x % 10; x /= 10; }
    return p;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    const int NMax = 1000;
    int n;
    std::cout << "Введи n: ";
    std::cin >> n;
    if (n < 1 || n > NMax) { std::cerr << "Неверное n\n"; return 1; }

    int a[NMax];
    for (int i = 0; i < n; ++i) std::cin >> a[i];

    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            int x = a[j], y = a[j + 1];

            int sx = digitSum(x),  sy = digitSum(y);
            int px = digitProd(x), py = digitProd(y);

            bool change = false;
            if (sx > sy) change = true;
            else if (sx == sy) {
                if (px > py) change = true;
                else if (px == py && x > y) change = true;
            }

            if (change) std::swap(a[j], a[j + 1]);
        }
    }

    for (int i = 0; i < n; ++i) std::cout << a[i] << " ";
    std::cout << "\n";
    return 0;
}