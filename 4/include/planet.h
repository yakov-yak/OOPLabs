#pragma once

#include "celestial_body.h"

class Planet : public CelestialBody {
private:
    double M;
    double R;
    double T;

public:
    Planet();
    Planet(double mass, double radius, double temperature);

    double metric() const override;

    void print(std::ostream& out) const override;
    void read(std::istream& in) override;

    CelestialBody* clone() const override;

    bool isHabitable() const;
};