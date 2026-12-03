#pragma once

class ComplexNumber;

// Abstract criterion interface. It knows only the payload type.
class Criterion {
public:
    virtual ~Criterion() = default;
    virtual bool matches(const ComplexNumber& value) const = 0;
};
