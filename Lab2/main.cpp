#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

// ---------- Задача 1: простота ----------
bool isPrime(int n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i*i <= n; i += 2)
        if (n % i == 0) return false;
    return true;
}

// ---------- Задача 2: цифры числа ----------
void taskDigits() {
    long long n;
    std::cout << "Задача 2. Введи натуральное число: ";
    std::cin >> n;

    int sum = 0, mn = 10, mx = -1;
    while (n > 0) {
        int d = n % 10;
        sum += d;
        if (d < mn) mn = d;
        if (d > mx) mx = d;
        n /= 10;
    }

    std::cout << "сумма: " << sum << "\n"
              << "мин:   " << mn  << "\n"
              << "макс:  " << mx  << "\n\n";
}

// ---------- Задача 3: мин/макс последовательности ----------
void taskSequence() {
    int count;
    std::cout << "Задача 3. Сколько чисел? ";
    std::cin >> count;

    long long x, mn, mx;
    std::cout << "Вводи числа: ";
    std::cin >> mn;
    mx = mn;

    for (int i = 1; i < count; ++i) {
        std::cin >> x;
        if (x < mn) mn = x;
        if (x > mx) mx = x;
    }

    std::cout << "мин:  " << mn << "\n"
              << "макс: " << mx << "\n\n";
}

// ---------- main: все три задачи подряд ----------
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    int n;
    std::cout << "Задача 1. Введи число: ";
    std::cin >> n;
    std::cout << (isPrime(n) ? "ПРОСТОЕ" : "НЕ ПРОСТОЕ") << "\n\n";

    taskDigits();
    taskSequence();

    return 0;
}