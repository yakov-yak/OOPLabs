#pragma once

#include <iostream>
#include <cmath>

class CelestialBody {
public:
    static constexpr double G = 6.674e-11;
    static constexpr double EPS = 1e-6;

    virtual ~CelestialBody() = default;

    // Главная характеристика небесного тела
    virtual double metric() const = 0;

    // Полиморфный ввод и вывод
    virtual void print(std::ostream& out) const = 0;
    virtual void read(std::istream& in) = 0;

    // Приведение к числовому типу
    explicit operator double() const {
        return metric();
    }

    // Сравнение по метрике
    bool operator==(const CelestialBody& other) const
    {return std::abs(metric() - other.metric()) <= EPS;}

    // Создание полиморфной копии
    virtual CelestialBody* clone() const = 0;
};

// Операторы определяются один раз
std::ostream& operator<<(std::ostream& out, const CelestialBody& body);

std::istream& operator>>(std::istream& in, CelestialBody& body);