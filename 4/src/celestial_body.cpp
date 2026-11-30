#include "../include/celestial_body.h"

std::ostream& operator<<(std::ostream& out, const CelestialBody& body)
{
    body.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, CelestialBody& body)
{
    body.read(in);
    return in;
}