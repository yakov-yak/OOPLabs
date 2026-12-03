#pragma once

#include <cstddef>
#include <cmath>
#include <iosfwd>

class ComplexNumber {
public:
    double re{};
    double im{};

    ComplexNumber() noexcept;
    ComplexNumber(double real, double imaginary) noexcept;
    ComplexNumber(const ComplexNumber& other) noexcept;
    ComplexNumber(ComplexNumber&& other) noexcept;
    ComplexNumber& operator=(const ComplexNumber& other) noexcept;
    ComplexNumber& operator=(ComplexNumber&& other) noexcept;
    ~ComplexNumber();

    double modulus() const noexcept;
    static int liveCount() noexcept;

    // BST key is modulus only. Equal moduli are duplicate keys.
    friend bool operator<(const ComplexNumber& lhs,
                          const ComplexNumber& rhs) noexcept;
    friend bool operator==(const ComplexNumber& lhs,
                           const ComplexNumber& rhs) noexcept;
    friend std::ostream& operator<<(std::ostream& out,
                                    const ComplexNumber& value);

private:
    static int live_count_;
};
