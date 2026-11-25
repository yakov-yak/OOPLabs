
#include "../include/polynomial.h"

#include <gtest/gtest.h>
#include <cmath>
#include <sstream>
#include <utility>

// 1. Проверка конструктора по умолчанию
TEST(PolynomialTest, DefaultConstructor)
{
    Polynomial p;

    EXPECT_EQ(p.degree(), -1);
    EXPECT_DOUBLE_EQ(p.evaluate(5.0), 0.0);
}

// 2. Проверка конструктора с коэффициентами
TEST(PolynomialTest, ConstructorWithCoefficients)
{
    double c[] = {1.0, 2.0, 3.0};

    Polynomial p(c, 2);

    EXPECT_EQ(p.degree(), 2);
    EXPECT_DOUBLE_EQ(p.evaluate(2.0), 17.0);
}

// 3. Проверка сокращения степени (trim)
TEST(PolynomialTest, TrimTrailingZeros)
{
    double c[] = {1.0, 2.0, 0.0, 0.0};

    Polynomial p(c, 3);

    EXPECT_EQ(p.degree(), 1);
    EXPECT_DOUBLE_EQ(p.evaluate(2.0), 5.0);
}

// 4. Проверка нулевого многочлена
TEST(PolynomialTest, ZeroPolynomial)
{
    double c[] = {0.0, 0.0, 0.0};

    Polynomial p(c, 2);

    EXPECT_EQ(p.degree(), -1);
    EXPECT_DOUBLE_EQ(p.evaluate(10.0), 0.0);
}

// 5. Проверка копирующего конструктора
TEST(PolynomialTest, CopyConstructor)
{
    double c[] = {1.0, 2.0, 3.0};

    Polynomial a(c, 2);
    Polynomial b(a);

    EXPECT_EQ(b.degree(), 2);
    EXPECT_DOUBLE_EQ(b.evaluate(2.0), 17.0);
    EXPECT_TRUE(a.is_equal(b));
}

// 6. Проверка независимости копии
TEST(PolynomialTest, CopyIndependence)
{
    double c[] = {1.0, 2.0};

    Polynomial a(c, 1);
    Polynomial b(a);

    double d[] = {1.0};

    Polynomial other(d, 0);

    b.add(other);

    EXPECT_DOUBLE_EQ(a.evaluate(2.0), 5.0);
    EXPECT_DOUBLE_EQ(b.evaluate(2.0), 6.0);
}

// 7. Проверка перемещающего конструктора
TEST(PolynomialTest, MoveConstructor)
{
    double c[] = {1.0, 2.0};

    Polynomial a(c, 1);
    Polynomial b(std::move(a));

    EXPECT_EQ(b.degree(), 1);
    EXPECT_DOUBLE_EQ(b.evaluate(2.0), 5.0);

    EXPECT_EQ(a.degree(), -1);
    EXPECT_DOUBLE_EQ(a.evaluate(2.0), 0.0);
}

// 8. Проверка копирующего присваивания
TEST(PolynomialTest, CopyAssignment)
{
    double c1[] = {1.0, 2.0};
    double c2[] = {5.0, 6.0, 7.0};

    Polynomial a(c1, 1);
    Polynomial b(c2, 2);

    b = a;

    EXPECT_EQ(b.degree(), 1);
    EXPECT_DOUBLE_EQ(b.evaluate(2.0), 5.0);
    EXPECT_TRUE(a.is_equal(b));
}

// 9. Проверка перемещающего присваивания
TEST(PolynomialTest, MoveAssignment)
{
    double c1[] = {1.0, 2.0};
    double c2[] = {5.0, 6.0};

    Polynomial a(c1, 1);
    Polynomial b(c2, 1);

    b = std::move(a);

    EXPECT_EQ(b.degree(), 1);
    EXPECT_DOUBLE_EQ(b.evaluate(2.0), 5.0);

    EXPECT_EQ(a.degree(), -1);
}

// 10. Проверка сложения многочленов
TEST(PolynomialTest, Addition)
{
    double c1[] = {1.0, 2.0};
    double c2[] = {0.0, 1.0, 1.0};

    Polynomial a(c1, 1);
    Polynomial b(c2, 2);

    a.add(b);

    // 1 + 3x + x^2
    EXPECT_EQ(a.degree(), 2);
    EXPECT_DOUBLE_EQ(a.evaluate(2.0), 11.0);
}

// 11. Проверка умножения многочленов
TEST(PolynomialTest, Multiplication)
{
    double c1[] = {1.0, 2.0};
    double c2[] = {0.0, 1.0, 1.0};

    Polynomial a(c1, 1);
    Polynomial b(c2, 2);

    a.mul(b);

    // x + 3x^2 + 2x^3
    EXPECT_EQ(a.degree(), 3);
    EXPECT_DOUBLE_EQ(a.evaluate(2.0), 30.0);
}

// 12. Проверка сравнения с точностью eps
TEST(PolynomialTest, IsEqualWithEpsilon)
{
    double c1[] = {1.0, 2.0};
    double c2[] = {1.0 + 1e-6, 2.0};
    double c3[] = {1.0, 3.0};

    Polynomial a(c1, 1);
    Polynomial b(c2, 1);
    Polynomial c(c3, 1);

    EXPECT_TRUE(a.is_equal(b, 1e-4));
    EXPECT_FALSE(a.is_equal(c, 1e-4));
}
