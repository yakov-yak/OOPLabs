#include "../include/moon.h"

#include <stdexcept>

Moon::Moon()
    : M(1.0), R(1.0), T_orbit(1.0), T_rot(1.0) {}

Moon::Moon(double mass, double radius,
           double orbitPeriod, double rotationPeriod)
    : M(mass), R(radius),
      T_orbit(orbitPeriod), T_rot(rotationPeriod) {
    if (M <= 0 || R <= 0 ||
        T_orbit <= 0 || T_rot <= 0)
        throw std::invalid_argument("Invalid moon parameters");
}

double Moon::metric() const {return G * M / (R * R);}

bool Moon::tidallyLocked() const
{
    return std::abs(T_orbit - T_rot) < EPS * T_orbit;
}

void Moon::print(std::ostream& out) const
{
    out << "Moon: M=" << M
        << " kg R=" << R
        << " m T_orbit=" << T_orbit
        << " s T_rot=" << T_rot
        << " s g=" << metric()
        << " m/s^2";
}

void Moon::read(std::istream& in)
{
    double mass, radius, orbit, rotation;

    in >> mass >> radius >> orbit >> rotation;

    if (!in)
        return;

    if (mass <= 0 || radius <= 0 ||
        orbit <= 0 || rotation <= 0) {
        in.setstate(std::ios::failbit);
        return;
    }

    M = mass;
    R = radius;
    T_orbit = orbit;
    T_rot = rotation;
}

CelestialBody* Moon::clone() const {return new Moon(*this);}