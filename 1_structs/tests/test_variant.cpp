
#include <gtest/gtest.h>
#include <iostream>
#include <sstream>
#include "array_ops.h"

using namespace std;

// Тест создания пустого массива
TEST(ArrayTests, CreateEmpty) {
    size_t size = 5;
    int* arr = array_create_empty(size);

    ASSERT_NE(arr, nullptr);

    for (size_t i = 0; i < size; i++) {
        EXPECT_EQ(arr[i], 0);
    }

    delete[] arr;
}

// Тест создания массива с вводом элементов
TEST(ArrayTests, Create) {
    istringstream input("\n0 1 2");
    ostringstream output;

    streambuf* old_cin = cin.rdbuf(input.rdbuf());
    streambuf* old_cout = cout.rdbuf(output.rdbuf());

    size_t size = 3;
    int* arr = array_create(size);

    cin.rdbuf(old_cin);
    cout.rdbuf(old_cout);

    ASSERT_NE(arr, nullptr);

    EXPECT_EQ(arr[0], 0);
    EXPECT_EQ(arr[1], 1);
    EXPECT_EQ(arr[2], 2);

    delete[] arr;
}

// Тест удаления массива
TEST(ArrayTests, Delete) {
    int* arr = array_create_empty(3);

    array_delete(arr);

    EXPECT_EQ(arr, nullptr);
}

// Тест изменения размера массива
TEST(ArrayTests, Resize) {
    size_t size = 3;

    int* arr = new int[3]{1, 2, 3};

    arr = array_resize(arr, size, 5);

    EXPECT_EQ(size, 5);

    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
    EXPECT_EQ(arr[3], 0);
    EXPECT_EQ(arr[4], 0);

    delete[] arr;
}

// Тест вставки элемента
TEST(ArrayTests, Insert) {
    size_t size = 3;

    int* arr = new int[3]{1, 2, 3};

    arr = array_insert(arr, size, 1, 10);

    EXPECT_EQ(size, 4);

    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 10);
    EXPECT_EQ(arr[2], 2);
    EXPECT_EQ(arr[3], 3);

    delete[] arr;
}

// Тест удаления элемента
TEST(ArrayTests, Remove) {
    size_t size = 3;

    int* arr = new int[3]{1, 2, 3};

    arr = array_remove(arr, size, 1);

    EXPECT_EQ(size, 2);

    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 3);

    delete[] arr;
}

// Тест вывода массива
TEST(ArrayTests, Print) {
    int arr[3] = {10, 20, 30};

    ostringstream output;
    streambuf* old_cout = cout.rdbuf(output.rdbuf());

    array_print(arr, 3);

    cout.rdbuf(old_cout);

    string result = output.str();

    EXPECT_NE(result.find("10"), string::npos);
    EXPECT_NE(result.find("20"), string::npos);
    EXPECT_NE(result.find("30"), string::npos);
    EXPECT_NE(result.find("3"), string::npos);
}

// 8. Тест обмена элементов
TEST(ArrayTests, SwapElements) {
    int* arr = new int[3]{1, 2, 3};

    array_swap_elements(arr, 0, 2);

    EXPECT_EQ(arr[0], 3);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 1);

    delete[] arr;
}

// Тест сортировки вставками
TEST(ArrayTests, InsertionSort) {
    int* arr = new int[5]{5, 2, 8, 1, 3};

    array_insertion_sort(arr, 5);

    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
    EXPECT_EQ(arr[3], 5);
    EXPECT_EQ(arr[4], 8);

    delete[] arr;
}

// Тест циклического сдвига влево
TEST(ArrayTests, RotateLeft) {
    int* arr = new int[5]{1, 2, 3, 4, 5};

    array_rotate_left(arr, 5, 1);

    EXPECT_EQ(arr[0], 2);
    EXPECT_EQ(arr[1], 3);
    EXPECT_EQ(arr[2], 4);
    EXPECT_EQ(arr[3], 5);
    EXPECT_EQ(arr[4], 1);

    delete[] arr;
}

// Тест бинарного поиска
TEST(ArrayTests, BinarySearch) {
    const int arr[5] = {1, 3, 5, 7, 9};

    size_t index = 0;

    bool result = array_binary_search(arr, 5, 7, index);

    EXPECT_TRUE(result);
    EXPECT_EQ(index, 3);
}
