#include <iostream>
using namespace std;

size_t get_int() {
    cin.ignore(SIZE_T_MAX, '\n');
    int value;
    while (!(cin >> value)) {
        cout << "Неправильный ввод! Попробуйте ещё раз!\n";
        cin.clear();
        cin.ignore(SIZE_T_MAX, '\n');
    }
    return value;
}

size_t get_size_t() {
    cin.ignore(SIZE_T_MAX, '\n');
    size_t value;
    while (!(cin >> value)) {
        cout << "Неправильный ввод! Попробуйте ещё раз!\n";
        cin.clear();
        cin.ignore(SIZE_T_MAX, '\n');
    }
    return value;
}