#pragma once

#include "Criterion.h"

class ModulusIntervalCriterion final : public Criterion {
public:
    ModulusIntervalCriterion(double lo, double hi);
    bool matches(const ComplexNumber& value) const override;

private:
    double lo_;
    double hi_;
};
