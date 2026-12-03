#include "../include/ComplexNumber.h"
#include <iomanip>
#include <ostream>
int ComplexNumber::live_count_ = 0;

ComplexNumber::ComplexNumber() noexcept : re(0.0), im(0.0) {
    ++live_count_;
}

ComplexNumber::ComplexNumber(double real, double imaginary) noexcept
    : re(real), im(imaginary) {
    ++live_count_;
}

ComplexNumber::ComplexNumber(const ComplexNumber& other) noexcept
    : re(other.re), im(other.im) {
    ++live_count_;
}

ComplexNumber::ComplexNumber(ComplexNumber&& other) noexcept
    : re(other.re), im(other.im) {
    ++live_count_;
    other.re = 0.0;
    other.im = 0.0;
}

ComplexNumber& ComplexNumber::operator=(const ComplexNumber& other) noexcept {
    if (this != &other) {
        re = other.re;
        im = other.im;
    }
    return *this;
}

ComplexNumber& ComplexNumber::operator=(ComplexNumber&& other) noexcept {
    if (this != &other) {
        re = other.re;
        im = other.im;
        other.re = 0.0;
        other.im = 0.0;
    }
    return *this;
}

ComplexNumber::~ComplexNumber() {
    --live_count_;
}

double ComplexNumber::modulus() const noexcept {
    return std::hypot(re, im);
}

int ComplexNumber::liveCount() noexcept {
    return live_count_;
}

bool operator<(const ComplexNumber& lhs, const ComplexNumber& rhs) noexcept {return lhs.modulus() < rhs.modulus();}

bool operator==(const ComplexNumber& lhs, const ComplexNumber& rhs) noexcept {return !(lhs < rhs) && !(rhs < lhs);}

std::ostream& operator<<(std::ostream& out, const ComplexNumber& value) {
    return out << std::setprecision(6) << value.re << ' ' << value.im;
}
