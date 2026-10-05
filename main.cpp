#include "array_ops.h"
#include <cstddef>
#include <iostream>

using namespace std;

// Вариант 3. A · Массивы. Сортировка вставками по возрастанию; затем
// void array_rotate_left(int* arr, size_t size, size_t k) — циклический сдвиг
// влево на k (например, разворотом трёх отрезков). Пример: массив {4, 2, 5, 1,
// 3} → сортировка {1, 2, 3, 4, 5} → сдвиг на k=2 → {3, 4, 5, 1, 2}.

int *array_create_empty(size_t size) { return new int[size]{}; }
int *array_create(size_t size) // 1
{
    int *array = array_create_empty(size);
    int value;
    for (size_t i = 0; i < size; i++) {
        while (!(cin >> value)) {
            cout << "Неправильный ввод!\nПопробуйте ещё раз!\n";
            cin.clear();
            cin.ignore(SIZE_T_MAX, '\n');
        }
    }
    return array;
}

int *array_insert(int *arr, size_t &size, size_t pos, int value) { // 3
    int *temp_arr = array_create_empty(size + 1);

    for (size_t i = 0; i < pos; i++)
        *(temp_arr + i) = *(arr + i);
    *(temp_arr + pos) = value;
    for (size_t i = pos + 1; i < size; i++)
        *(temp_arr + i) = *(arr + i - 1);
    array_delete(arr);
    size++;
    return temp_arr;
}

int *array_remove(int *arr, size_t &size, size_t pos) { // 4
    int *temp_arr = array_create_empty(size - 1);
    for (size_t i = 0; i < pos; i++)
        *(temp_arr + i) = *(arr + i);
    for (size_t i = pos + 1; i < size; i++)
        *(temp_arr + i - 1) = *(arr + i);
    array_delete(arr);
    size--;
    return temp_arr;
}

void array_print(const int *arr, size_t size) { // 2
    if (arr == nullptr) {
        cout << "Массив пуст\n";
        return;
    }
    cout << "Индексы:\t";
    for (size_t i = 0; i < size; i++)
        cout << i << "\t";
    cout << "\nЭлементы:\t";
    for (size_t i = 0; i < size; i++) {
        cout << *(arr + i) << "\t";
    }
    cout << "\nЕго размер " << size << " .\n";
}

int *array_resize(int *arr, size_t &size, size_t new_size) { // 5
    int *temp_arr = array_create_empty(new_size);
    for (size_t i = 0; i < new_size; i++) {
        *(temp_arr + i) = (i < size) ? *(arr + i) : 0;
    }
    array_delete(arr);
    size = new_size;
    return temp_arr;
}

void array_delete(int *&arr) // 0
{
    delete[] arr;
    arr = nullptr;
}

void wait_for_enter() // утилита
{
    cin.ignore(INT_MAX,
               '\n'); // пропустить всё до ближайшего Enter, включительно
    cout << "\n\nНажмите Enter, чтобы продолжить.";
    for (char x = '\0'; x != '\n';)
        cin.get(x);
}

// int get_int() {
//     int value;
//     while (!(cin >> value)) {
//         cout << "\nНеправильный ввод! Попробуйте ещё раз!\n";
//         cin.clear();
//         cin.ignore(INT_MAX, '\n');
//     }
//     cout << "ВВЕЛИ ЭТО ЧИСЛО " << value;
//     return value;
// }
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

// глобальные переменные

int main() {
    bool keepGoing = true;
    unsigned short userInput;
    size_t array_size;
    int *array = nullptr;

    while (keepGoing) {
        cout << "\n1. Создать массив\t\t2. Напечатать\n"
             << "3. Вставить элемент\t\t4. Удалить элемент\n"
             << "5. Изменить размер\t\t6. Печать\n"
             << "7. Выполнить алгоритм\t\t0. Выход\n\n";
        cout << "Выберите команду: ";

        while (!(cin >> userInput)) {
            cout << "Введите число от 0 до 7!\n";
            cin.clear();
            cin.ignore();
        }
        switch (userInput) {
        default: {
            cout << "\n\nВы ввели команду, которой нету в списке, либо она не "
                    "реализованна --> вы дурачок.\n";
            break;
        }
        case 0: {
            // ЗДЕСЬ ДОЛЖНА БЫТЬ ЛОГИКА КОНЦА ПРОГРАММЫ
            array_delete(array);
            cout << "\n\nКонец программы. Пока-пока!\n";
            cout << "https://c.tenor.com/1FfulsrS60oAAAAC/tenor.gif\n\n";
            keepGoing = false;
            break;
        }
        case 1: {
            array_delete(array);
            cout << "Введите размер массива: ";
            cin >> array_size;
            
            array = array_create(array_size);
            break;
        }

        case 2: {
            cout << "Вывод массива:\n";
            array_print(array, array_size);
            break;
        }

        case 3: {
            cout << "Введите номер элемента в списке:\n";
            size_t pos = get_size_t();
            if (pos > array_size) {
                cout << "Позиция не может быть такой!\n "
                        "Попробуйте ещё "
                        "раз!\n";
            }
            cout << "Введите значение элемента: ";
            array = array_insert(array, array_size, pos, (int)get_size_t());
            break;
        }

        case 4: {
            cout << "Введите номер элемента в списке:\n";
            size_t pos = get_size_t();
            if (pos >= array_size) {
                cout << "Позиция не может быть такой!\n "
                        "Попробуйте ещё "
                        "раз!\n";
            }
            array = array_remove(array, array_size, pos);
            break;
        }

        case 5: {
            cout << "Введите новый размер для массива: ";
            array = array_resize(array, array_size, (int)get_size_t());
        }
        }
        // if (keepGoing)
        //     wait_for_enter();
    }
    return 0;
}