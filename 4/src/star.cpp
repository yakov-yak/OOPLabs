#include "../include/star.h"

#include <stdexcept>

Star::Star() : M(1.0), R(1.0), T(5800.0) {}

Star::Star(double mass, double radius, double temperature)
    : M(mass), R(radius), T(temperature) {
    if (M <= 0 || R <= 0 || T <= 0)
        throw std::invalid_argument("Invalid star parameters");
}

double Star::metric() const
{
    return G * M / (R * R);
}

char Star::stellarClass() const
{
    if (T >= 30000) return 'O';
    if (T >= 10000) return 'B';
    if (T >= 7500) return 'A';
    if (T >= 6000) return 'F';
    if (T >= 5200) return 'G';
    if (T >= 3700) return 'K';
    return 'M';
}

void Star::print(std::ostream& out) const {
    out << "Star: M=" << M
        << " kg R=" << R
        << " m T=" << T
        << " K g=" << metric()
        << " m/s^2";
}

void Star::read(std::istream& in)
{
    double mass, radius, temperature;

    in >> mass >> radius >> temperature;

    if (!in)
        return;

    if (mass <= 0 || radius <= 0 || temperature <= 0) {
        in.setstate(std::ios::failbit);
        return;
    }

    M = mass;
    R = radius;
    T = temperature;
}

CelestialBody* Star::clone() const { return new Star(*this);}