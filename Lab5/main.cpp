#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

#include "functions.hpp"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    int number = 0;
    std::cout << "Введите натуральное число: ";
    std::cin >> number;

    std::cout << "Перевёрнутое число: "
              << numberUtils::reverseNumber(number);

    return 0;
}
