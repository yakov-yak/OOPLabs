
#pragma once

#include <iostream>

class Polynomial {
private:
    double* coefficients_;
    int degree_;

    void trim();
    void swap(Polynomial& other) noexcept;

public:
    // Конструкторы
    Polynomial();
    Polynomial(const double* coefficients, int degree);

    // Копирующий конструктор
    Polynomial(const Polynomial& other);
    // Перемещающий конструктор
    Polynomial(Polynomial&& other) noexcept;

    // Деструктор
    ~Polynomial();

    // Копирующее присваивание
    Polynomial& operator=(const Polynomial& other);

    // Перемещающее присваивание
    Polynomial& operator=(Polynomial&& other) noexcept;


    // Арифметические операции
    void add(const Polynomial& other);
    void mul(const Polynomial& other);

    // Вычисление значения многочлена
    double evaluate(double x) const;

    // Задание варианта: сравнение степеней и каждого коэффициента с точностью eps
    bool is_equal(const Polynomial& other, double eps = 1e-9) const noexcept;

    // Вывод многочлена
    void print(std::ostream& out) const;

    // Получение степени
    inline int degree() const {return degree_;};
};