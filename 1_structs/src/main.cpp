#include "../include/array_ops.h"
#include "../include/utils.h"
#include <cstddef>
#include <iostream>

using namespace std;
int main() {
    bool keepGoing = true;
    unsigned short userInput;
    size_t array_size;
    int *array = nullptr;

    while (keepGoing) {
        cout << "\n1. Создать массив\t\t2. Напечатать\n"
             << "3. Вставить элемент\t\t4. Удалить элемент\n"
             << "5. Изменить размер\t\t6. Бинарный поиск\n"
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
            cout << "\nВведите размер массива: ";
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
            array = array_insert(array, array_size, pos, get_int());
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
            cout << "Введите новый размер для массива:\n";
            int new_size = get_int();
            array = array_resize(array, array_size, new_size);
            cout << "Новый массив размером " << new_size << ":\n";
            array_print(array, array_size);
            break;
        }
        case 6: {
            cout << "Ну вот типа должен быть бинарный поиск да...";
            cout << "Введите какое значение мы ищем:\n";
            int key = get_int();
            size_t index;
            cout << "Сортируем массив перед поиском.\n";
            array_insertion_sort(array, array_size);
            cout << "Отсортированный массив:\n";
            array_print(array, array_size);
            if (!array_binary_search(array, array_size, key, index)) {
                cout << "Такого значения нет в массиве!\n";
                break;
            }
            cout << "\nЗначение " << key << " находится под индексом " << index << " массива.\n";
            break;
        }
        case 7: {
            cout << "Алгоритм варианта. Циклический сдвиг влево :\n";
            cout << "Применяем сортировку вставками!\n";
            array_insertion_sort(array, array_size);
            cout << "Отсортированный массив:\n";
            array_print(array, array_size);
            cout << "На сколько сдвинуть массив влево?\n";
            size_t k = get_size_t();
            array_rotate_left(array, array_size, k);
            cout << "Отсортированный массив, сдвинутый влево на " << k << ":\n";
            array_print(array, array_size);
        }
        }
    }
    return 0;
}