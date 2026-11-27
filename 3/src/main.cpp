#include "../include/ip_address_set.h"
#include <iostream>
#include <utility>

int main() {
    IPAddressSet A;
    IPAddressSet B;

    A += IPAddress(192, 168, 1, 1);
    A += IPAddress(10, 0, 0, 1);
    A += IPAddress(172, 16, 0, 1);

    // Повторное добавление
    A += IPAddress(10, 0, 0, 1);

    B += IPAddress(10, 0, 0, 1);
    B += IPAddress(192, 168, 1, 1);
    B += IPAddress(8, 8, 8, 8);

    std::cout << "A = " << A << '\n';
    std::cout << "B = " << B << '\n';

    // Проверка принадлежности
    IPAddress ip(10, 0, 0, 1);

    std::cout << "Contains " << ip << ": " << A.contains(ip) << '\n';

    std::cout << "A(ip): " << A(ip) << '\n';

    // Удаление
    A.remove(IPAddress(172, 16, 0, 1));

    std::cout << "A after remove: " << A << '\n';

    // Объединение
    IPAddressSet U = A | B;
    std::cout << "A | B = " << U << '\n';

    // Пересечение
    IPAddressSet I = A & B;
    std::cout << "A & B = " << I << '\n';

    // Разность
    IPAddressSet D = A - B;
    std::cout << "A - B = " << D << '\n';

    // Индексация
    if (!A.empty())
        std::cout << "A[0] = " << A[0] << '\n';

    // Копирование
    IPAddressSet C = A;
    std::cout << "Copy C = " << C << '\n';

    // Копирующее присваивание
    C = B;
    std::cout << "C = B: " << C << '\n';

    // Перемещение
    IPAddressSet M = std::move(C);

    std::cout << "M = " << M << '\n';
    std::cout << "C after move = " << C << '\n';

    // Сравнение
    std::cout << "A == B: " << (A == B) << '\n';
    std::cout << "A != B: " << (A != B) << '\n';

    // Capacity
    std::cout << "Size: " << A.size() << '\n';
    std::cout << "Capacity: " << A.capacity() << '\n';

    std::cout << "That's all, folks! https://c.tenor.com/xvo8-YQ78P0AAAAC/tenor.gif\n";

    return 0;
}