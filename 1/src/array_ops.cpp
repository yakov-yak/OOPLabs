#include <iostream>

using namespace std;
int *array_create_empty(size_t size) { return new int[size]{}; }

int *array_create(size_t size)
{
    cin.ignore(SIZE_T_MAX, '\n');
    int *array = array_create_empty(size);
    int value;
    for (size_t i = 0; i < size; i++) {
        cout << "\nВведите элемент " << i << ": ";
        while (!(cin >> value)) {
            cout << "Неправильный ввод!\nПопробуйте ещё раз!\n";
            cin.clear();
            cin.ignore(SIZE_T_MAX, '\n');
        }
        *(array + i) = value;
    }
    return array;
}
void array_delete(int *&arr) {
    delete[] arr;
    arr = nullptr;
}

int *array_resize(int *arr, size_t &size, size_t new_size) {
    int *temp_arr = array_create_empty(new_size);
    for (size_t i = 0; i < new_size; i++) {
        *(temp_arr + i) = (i < size) ? *(arr + i) : 0;
    }
    array_delete(arr);
    size = new_size;
    return temp_arr;
}

int *array_insert(int *arr, size_t &size, size_t pos, int value) {
    int *temp_arr = array_create_empty(size + 1);

    for (size_t i = 0; i < pos; i++)
        *(temp_arr + i) = *(arr + i);
    *(temp_arr + pos) = value;
    for (size_t i = pos + 1; i < size + 1; i++)
        *(temp_arr + i) = *(arr + i - 1);
    array_delete(arr);
    size++;
    return temp_arr;
}

int *array_remove(int *arr, size_t &size, size_t pos) {
    int *temp_arr = array_create_empty(size - 1);
    for (size_t i = 0; i < pos; i++)
        *(temp_arr + i) = *(arr + i);
    for (size_t i = pos + 1; i < size; i++)
        *(temp_arr + i - 1) = *(arr + i);
    array_delete(arr);
    size--;
    return temp_arr;
}

void array_print(const int *arr, size_t size) {
    if (arr == nullptr) {
        cout << "Массив пуст\n";
        return;
    }
    cout << "\nИндексы:\t";
    for (size_t i = 0; i < size; i++)
        cout << i << "\t";
    cout << "\nЗначение:\t";
    for (size_t i = 0; i < size; i++) {
        cout << *(arr + i) << "\t";
    }
    cout << "\n\nЕго размер:\t" << size << " .\n";
}

void array_swap_elements(int *&arr, size_t pos1, size_t pos2) {
    int temp = *(arr + pos1);
    *(arr + pos1) = *(arr + pos2);
    *(arr + pos2) = temp;
}
void array_insertion_sort(int *&arr, size_t size) {
    switch (size) {
    case 0: {
        cout << "\nМассив пуст, так что сортировать нечего.\n";
        return;
    }
    case 1: {
        cout << "Массив равен единице, так что сортировать нечего.";
        return;
    }
    }
    for (size_t i = 0; i < size; i++) // 5 4 7 3 6
        for (size_t j = i; j > 0 && *(arr + j - 1) > *(arr + j); j--)
            array_swap_elements(arr, j, j - 1);
}

void array_rotate_left(int *&arr, size_t size, size_t k) {
    int *temp = array_create_empty(size);
    for (size_t i = k; i < size; i++)
        *(temp + i - k) = *(arr + i);
    for (size_t i = 0; i < size - k - 1; i++)
        *(temp + size - k + i) = *(arr + i);
    arr = temp;
}

bool array_binary_search(const int *arr, size_t size, int target, size_t &out_index) {
    if (arr == nullptr)
        return false;
    size_t left = 0;
    size_t right = size - 1;
    size_t mid;
    int i = 0;
    // 100
    //
    while (left <= right) {
        i++;
        cout << "Итерация " << i << "\n";
        mid = (left + right) / 2;
        cout << "mid = " << mid << "\n";
        if (*(arr + mid) == target) {
            out_index = mid;
            return true;
        }
        if (*(arr + mid) < target)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return false;
}
