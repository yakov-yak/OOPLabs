#include "../include/polynomial.h"
#include <utility>

Polynomial::Polynomial() : coefficients_(nullptr), degree_(-1) {}

Polynomial::Polynomial(const double* coefficients, int degree) : coefficients_(degree > -1 ? new double[degree+1] : nullptr), degree_(degree)
{
    if (degree_ < 0)
        {
            std::cout << "Степень многочлена не может быть меньше 0!\n";
            return;
        }
    std::copy(coefficients, coefficients + degree_ + 1, coefficients_);
    trim();
}

Polynomial::Polynomial(const Polynomial& other)
    : coefficients_(other.degree_ > -1 ? new double[other.degree_+1]{} : nullptr),
    degree_(other.degree_)
{
    if (degree_ > -1)
        std::copy(other.coefficients_, other.coefficients_ + other.degree_ + 1, coefficients_);
}

Polynomial::Polynomial(Polynomial&& other) noexcept
    : coefficients_(std::exchange(other.coefficients_, nullptr)),
    degree_(std::exchange(other.degree_, -1)) {}

Polynomial::~Polynomial()
{
    delete[] coefficients_;
}

void Polynomial::trim()
{
    while (degree_ >= 0 && coefficients_[degree_] == 0.0)
        --degree_;

    if (degree_ == -1)
    {
        delete[] coefficients_;
        coefficients_ = nullptr;
    }
}

void Polynomial::swap(Polynomial& other) noexcept
{
    std::swap(coefficients_, other.coefficients_);
    std::swap(degree_, other.degree_);
}

Polynomial& Polynomial::operator=(const Polynomial& other)
{
    if (this != &other)
    {
        Polynomial tmp(other);
        swap(tmp);
    }

    return *this;
}

// Перемещающее присваивание
Polynomial& Polynomial::operator=(Polynomial&& other) noexcept
{
    if (this != &other)
    {
        delete[] coefficients_;

        coefficients_ = other.coefficients_;
        degree_ = other.degree_;

        other.coefficients_ = nullptr;
        other.degree_ = -1;
    }

    return *this;
}

void Polynomial::add(const Polynomial& other)
{
    int new_degree = (degree_ > other.degree_) ? degree_ : other.degree_;

    if (new_degree == -1)
        return;

    double* result = new double[new_degree + 1]{};

    for (int i = 0; i <= new_degree; ++i)
    {
        if (i <= degree_)
            result[i] += coefficients_[i];

        if (i <= other.degree_)
            result[i] += other.coefficients_[i];
    }

    delete[] coefficients_;

    coefficients_ = result;
    degree_ = new_degree;

    trim();
}

void Polynomial::mul(const Polynomial& other)
{
    if (degree_ == -1 || other.degree_ == -1) {
        delete[] coefficients_;
        coefficients_ = nullptr;
        degree_ = -1;
        std::cout << "Один из многочленов пуст.\n";
        return;
    }

    int new_degree = degree_ + other.degree_;

    double* result = new double[new_degree + 1]{};

    for (int i = 0; i <= degree_; ++i) {
        for (int j = 0; j <= other.degree_; ++j) {
            result[i + j] += coefficients_[i] * other.coefficients_[j];
        }
    }

    delete[] coefficients_;

    coefficients_ = result;
    degree_ = new_degree;

    trim();
}

double Polynomial::evaluate(double x) const
{
    double result = 0.0;

    for (int i = degree_; i >= 0; --i)
        result = x * result + coefficients_[i];  

    return result;
}

bool Polynomial::is_equal(const Polynomial& other, double eps) const noexcept {
    if ((degree_ != other.degree_ ) || (degree_ == -1) || (other.degree_ == -1))
        return false;


    for (size_t i = 0; i <= degree_; ++i)
        if (std::abs(coefficients_[i] - other.coefficients_[i]) >= eps)
            return false;

    return true;
}

void Polynomial::print(std::ostream& out) const
{
    if (degree_ == -1)
    {
        out << "0";
        return;
    }

    bool first = true;

    for (int i = degree_; i >= 0; --i)
    {
        double c = coefficients_[i];
        double abs_c = std::abs(c);

        if (abs_c <= 1e-9)
            continue;


        if (!first)
            out << (c > 0 ? " + " : " - ");
        else if (c < 0)
            out << "-";


        if (i == 0 || abs_c != 1.0)
            out << abs_c;

        if (i > 0)
        {
            out << "x";

            if (i > 1)
                out << "^" << i;
        }

        first = false;
    }
}

