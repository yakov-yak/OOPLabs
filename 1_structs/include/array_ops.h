#pragma once
#include <cstddef>
int *array_create_empty(size_t size);
int *array_create(size_t size);
void array_delete(int *&arr);
int *array_resize(int *arr, size_t &size, size_t new_size);
int *array_insert(int *arr, size_t &size, size_t pos, int value);
int *array_remove(int *arr, size_t &size, size_t pos);
void array_print(const int *arr, size_t size);

void array_swap_elements(int *&arr, size_t pos1, size_t pos2);
void array_insertion_sort(int *&arr, size_t size);
void array_rotate_left(int *&arr, size_t size, size_t k);
bool array_binary_search(const int *arr, size_t size, int target, size_t &out_index);