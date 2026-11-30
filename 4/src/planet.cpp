#include "../include/planet.h"

#include <stdexcept>

Planet::Planet()
    : M(1.0), R(1.0), T(290.0) {}

Planet::Planet(double mass, double radius, double temperature)
    : M(mass), R(radius), T(temperature) {
    if (M <= 0 || R <= 0 || T <= 0)
        throw std::invalid_argument("Invalid planet parameters");
}

double Planet::metric() const {return G * M / (R * R);}

bool Planet::isHabitable() const
{
    return std::abs(T - 290.0) < 60.0
        && metric() >= 5.0
        && metric() <= 15.0;
}

void Planet::print(std::ostream& out) const
{
    out << "Planet: M=" << M
        << " kg R=" << R
        << " m T=" << T
        << " K g=" << metric()
        << " m/s^2";
}

void Planet::read(std::istream& in)
{
    double mass, radius, temperature;

    in >> mass >> radius >> temperature;

    if (!in)
        return;

    if (mass <= 0 || radius <= 0 || temperature <= 0)
    {
        in.setstate(std::ios::failbit);
        return;
    }

    M = mass;
    R = radius;
    T = temperature;
}

CelestialBody* Planet::clone() const {return new Planet(*this);}