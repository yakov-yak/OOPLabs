#include "../include/ModulusIntervalCriterion.h"
#include "../include/ComplexNumber.h"

#include <stdexcept>

ModulusIntervalCriterion::ModulusIntervalCriterion(double lo, double hi) : lo_(lo), hi_(hi)
{
    if (lo > hi)
        throw std::invalid_argument("Interval lower bound must not exceed upper bound");
}

bool ModulusIntervalCriterion::matches(const ComplexNumber& value) const
{
    const double key = value.modulus();
    return lo_ <= key && key < hi_;
}
