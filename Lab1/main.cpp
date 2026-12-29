#include <iostream>
#include <limits>

#ifdef _WIN32 //?
#define NOMINMAX  //?        
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "========== 1. ТИПЫ ДАННЫХ ==========\n\n";

    std::cout << "short\n"
              << "  размер: " << sizeof(short) << " байт\n"
              << "  min: " << std::numeric_limits<short>::min() << "\n"
              << "  max: " << std::numeric_limits<short>::max() << "\n\n";

    std::cout << "int\n"
              << "  размер: " << sizeof(int) << " байт\n"
              << "  min: " << std::numeric_limits<int>::min() << "\n"
              << "  max: " << std::numeric_limits<int>::max() << "\n\n";

    std::cout << "long long\n"
              << "  размер: " << sizeof(long long) << " байт\n"
              << "  min: " << std::numeric_limits<long long>::min() << "\n"
              << "  max: " << std::numeric_limits<long long>::max() << "\n\n";

    std::cout << "unsigned short\n"
              << "  размер: " << sizeof(unsigned short) << " байт\n"
              << "  min: " << std::numeric_limits<unsigned short>::min() << "\n"
              << "  max: " << std::numeric_limits<unsigned short>::max() << "\n\n";

    std::cout << "unsigned int\n"
              << "  размер: " << sizeof(unsigned int) << " байт\n"
              << "  min: " << std::numeric_limits<unsigned int>::min() << "\n"
              << "  max: " << std::numeric_limits<unsigned int>::max() << "\n\n";

    std::cout << "unsigned long long\n"
              << "  размер: " << sizeof(unsigned long long) << " байт\n"
              << "  min: " << std::numeric_limits<unsigned long long>::min() << "\n"
              << "  max: " << std::numeric_limits<unsigned long long>::max() << "\n\n";

    std::cout << "char\n"
              << "  размер: " << sizeof(char) << " байт\n"
              << "  min: " << static_cast<int>(std::numeric_limits<char>::min()) << "\n" //?
              << "  max: " << static_cast<int>(std::numeric_limits<char>::max()) << "\n\n";

    std::cout << "float\n"
              << "  размер: " << sizeof(float) << " байт\n"
              << "  min: " << std::numeric_limits<float>::lowest() << "\n" //?
              << "  max: " << std::numeric_limits<float>::max() << "\n\n";

    std::cout << "double\n"
              << "  размер: " << sizeof(double) << " байт\n"
              << "  min: " << std::numeric_limits<double>::lowest() << "\n"
              << "  max: " << std::numeric_limits<double>::max() << "\n\n";

    std::cout << "long double\n"
              << "  размер: " << sizeof(long double) << " байт\n"
              << "  min: " << std::numeric_limits<long double>::lowest() << "\n"
              << "  max: " << std::numeric_limits<long double>::max() << "\n\n";

    std::cout << "bool\n"
              << "  размер: " << sizeof(bool) << " байт\n" //?
              << "  значения: false (0) / true (1)\n\n";


    std::cout << "========== 2. ОПЕРАЦИИ ==========\n\n";

    // --- Арифметика целых ---
    int a = 9, b = 2;
    std::cout << "int a = 9, b = 2\n"
              << "  a + b = " << a + b << "\n"
              << "  a - b = " << a - b << "\n"
              << "  a * b = " << a * b << "\n"
              << "  a / b = " << a / b << "  (целочисленное: 9/2 = 4)\n"
              << "  a % b = " << a % b << "  (остаток)\n\n";

    // --- Целочисленное vs вещественное деление ---
    float c = 9.f, d = 2.f; // 2.0, 2.0f
    std::cout << "float c = 9.f, d = 2.f\n"
              << "  c / d = " << c / d << "\n\n";

    std::cout << "int x = 1, y = 2\n"
              << "  (x + y) / 2   = " << (1 + 2) / 2   << "  (int, потеряли .5)\n"
              << "  (x + y) / 2.0 = " << (1 + 2) / 2.0 << "  (double)\n\n";

    // --- Переполнение unsigned (корректно по стандарту) ---
    unsigned int umax = std::numeric_limits<unsigned int>::max();
    std::cout << "unsigned int umax = UINT_MAX\n"
              << "  umax     = " << umax << "\n"
              << "  umax + 1 = " << umax + 1 << "  (заворачивается в 0)\n"
              << "  umax + 2 = " << umax + 2 << "\n\n";

    // --- Переполнение signed (через int, чтобы не ловить UB) ---//?
    short s_max = std::numeric_limits<short>::max();
    std::cout << "short s_max = SHRT_MAX\n"
              << "  s_max            = " << s_max << "\n"
              << "  s_max + 1 в int  = " << static_cast<int>(s_max) + 1 << "  (в int всё ок)\n"
              << "  если записать обратно в short -> переполнение (неопределенное поведение)\n\n";

    // --- Логические операции ---
    bool m = true, n = false;
    std::cout << "bool m = true, n = false\n"
              << "  m && n = " << (m && n) << "\n"
              << "  m || n = " << (m || n) << "\n"
              << "  !n     = " << (!n)     << "\n\n";

    // --- Сравнения ---
    std::cout << "9 и 2\n"
              << "  9 == 2 : " << (9 == 2) << "\n"
              << "  9 != 2 : " << (9 != 2) << "\n"
              << "  9 <  2 : " << (9 <  2) << "\n"
              << "  9 >  2 : " << (9 >  2) << "\n";

    return 0;
}