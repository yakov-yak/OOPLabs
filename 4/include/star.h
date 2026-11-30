#pragma once

#include "celestial_body.h"

class Star : public CelestialBody {
private:
    double M;
    double R;
    double T;

public:
    Star();
    Star(double mass, double radius, double temperature);

    double metric() const override;

    void print(std::ostream& out) const override;
    void read(std::istream& in) override;

    CelestialBody* clone() const override;

    // Специфичный метод звезды
    char stellarClass() const;
};