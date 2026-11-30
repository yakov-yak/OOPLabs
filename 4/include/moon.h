#pragma once

#include "celestial_body.h"

class Moon : public CelestialBody {
private:
    double M;
    double R;
    double T_orbit;
    double T_rot;

public:
    Moon();
    Moon(double mass, double radius,
         double orbitPeriod, double rotationPeriod);

    double metric() const override;

    void print(std::ostream& out) const override;
    void read(std::istream& in) override;

    CelestialBody* clone() const override;

    bool tidallyLocked() const;
};