#include <iostream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

// Дана целочисленная матрица {Aij}i=1..n,j=1..m (n,m<=100).
// Найти строку с наибольшим произведением элементов
// и заменить все элементы этой строки этим произведением.

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    const int NMax = 100;
    int n, m;
    std::cout << "Введи n и m: ";
    std::cin >> n >> m;
    if (n < 1 || n > NMax || m < 1 || m > NMax) {
        std::cerr << "Неправильные размеры\n";
        return 1;
    }

    int a[NMax][NMax];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            std::cin >> a[i][j];

    long long best = 1;
    int best_row = 0;
    for (int j = 0; j < m; ++j) best *= a[0][j];

    for (int i = 1; i < n; ++i) {
        long long p = 1;
        for (int j = 0; j < m; ++j) p *= a[i][j];
        if (p > best) {
            best = p;
            best_row = i;
        }
    }

    for (int j = 0; j < m; ++j)
        a[best_row][j] = static_cast<int>(best);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) std::cout << a[i][j] << " ";
        std::cout << "\n";
    }
    return 0;
}