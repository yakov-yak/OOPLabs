#pragma once

#include "Criterion.h"

class AllCriterion final : public Criterion {
public:
    bool matches(const ComplexNumber&) const override {
        return true;
    }
};
