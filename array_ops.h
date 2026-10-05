#pragma once
#include <cstddef>
int *array_create(size_t size, bool is_empty); // new int[size], +1 слот под '\0' не нужен
void array_delete(int*& arr); // delete[] и обнулить указатель
int* array_resize(int* arr, std::size_t& size, std::size_t new_size); // новая память + копия
int* array_insert(int* arr, std::size_t& size, std::size_t pos, int value); // вставка
int* array_remove(int* arr, std::size_t& size, std::size_t pos); // удаление
void array_print(const int* arr, std::size_t size);
// Third variant
void array_rotate_left(int* arr, size_t size, size_t k);
bool array_binary_search(const int* arr, std::size_t size, int target, std::size_t& out_index);