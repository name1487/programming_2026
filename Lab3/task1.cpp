#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

// Дана последовательность натуральных чисел {aj}j=1...n (n<=10000).
// Если в последовательности нет ни одного простого числа,
// упорядочить последовательность по неубыванию.

bool isPrime(long long num) {
    if (num < 2) return false;
    if (num == 2 || num == 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    // Шагаем через 6 и проверяем сразу d и d+2
    for (long long d = 5; d * d <= num; d += 6) {
        if (num % d == 0 || num % (d + 2) == 0) 
            return false;
    }
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    const int NMax = 10000;
    int n;
    std::cout << "Введи число элементов: ";
    std::cin >> n;
    if (n < 1 || n > NMax) {
        std::cerr << "Неправильное число элементов\n";
        return 1;
    }

    int a[NMax];
    std::cout << "Введи элементы: ";
    for (int i = 0; i < n; ++i) std::cin >> a[i];

    bool hasPrime = false;
    for (int i = 0; i < n; ++i)
        if (isPrime(a[i])) { hasPrime = true; break; }

    if (!hasPrime) {
        // Сортировка вставками (Insertion Sort)
        for (int i = 1; i < n; ++i) {
            int key = a[i]; // Берем текущий элемент
            int j = i - 1;  // Смотрим на элементы слева от него
            while (j >= 0 && a[j] > key) {
                a[j + 1] = a[j];
                j--;
            }
            a[j + 1] = key;
        }
    }

    for (int i = 0; i < n; ++i) std::cout << a[i] << " ";
    std::cout << "\n";
    return 0;
}