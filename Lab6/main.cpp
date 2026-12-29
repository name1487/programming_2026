#include <iostream>

// Вариант: long long, short, float, float, short — всего 20 байт.
// Младший байт записан первым (little-endian, как на x86).

int main() {
    // Массив из 20 байт. В нём "спрятаны" пять чисел.
    unsigned char data[] = {
        0xF9, 0xFF, 0x6A, 0x00, 0x00, 0x00, 0x00, 0x00, // long long (байты 0..7)
        0xA0, 0x00,                                     // short     (байты 8..9)
        0x00, 0x00, 0xB0, 0x40,                         // float     (байты 10..13)
        0x00, 0x00, 0x44, 0xC1,                         // float     (байты 14..17)
        0x7E, 0xFF                                      // short     (байты 18..19)
    };

    // data + 8  — адрес байта номер 8, и так далее.
    // reinterpret_cast<...> просто говорит: "читай байты по этому адресу
    // как число такого-то типа". Сами байты при этом не меняются.

    const long long* p1 = reinterpret_cast<const long long*>(data);  // 8 байт
    const short*     p2 = reinterpret_cast<const short*>(data + 8);      // 2 байта
    const float*     p3 = reinterpret_cast<const float*>(data + 10);     // 4 байта
    const float*     p4 = reinterpret_cast<const float*>(data + 14);     // 4 байта
    const short*     p5 = reinterpret_cast<const short*>(data + 18);     // 2 байта

    // Звёздочка *p означает "число, которое лежит по этому адресу".
    // Выводим в том же порядке, в каком числа записаны в варианте.

    std::cout << "long long: " << *p1 << "\n";
    std::cout << "short:     " << *p2 << "\n";
    std::cout << "float:     " << *p3 << "\n";
    std::cout << "float:     " << *p4 << "\n";
    std::cout << "short:     " << *p5 << "\n";

    return 0;
}