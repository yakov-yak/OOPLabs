#include "../include/ip_address.h"

IPAddress::IPAddress() : octets_{0, 0, 0, 0} {}

IPAddress::IPAddress(int a, int b, int c, int d) {
    if (a < 0 || a > 255 || b < 0 || b > 255 || c < 0 || c > 255 || d < 0 || d > 255) {
        throw "Invalid IP address";
    }

    octets_[0] = static_cast<unsigned char>(a);
    octets_[1] = static_cast<unsigned char>(b);
    octets_[2] = static_cast<unsigned char>(c);
    octets_[3] = static_cast<unsigned char>(d);
}

bool IPAddress::operator==(const IPAddress &other) const {
    for (int i = 0; i < 4; ++i)
        if (octets_[i] != other.octets_[i])
            return false;

    return true;
}

bool IPAddress::operator<(const IPAddress &other) const {
    for (int i = 0; i < 4; ++i) {
        if (octets_[i] < other.octets_[i])
            return true;

        if (octets_[i] > other.octets_[i])
            return false;
    }

    return false;
}

std::ostream &operator<<(std::ostream &os, const IPAddress &ip) {
    os << static_cast<int>(ip.octets_[0]) << "." << static_cast<int>(ip.octets_[1]) << "." << static_cast<int>(ip.octets_[2])
       << "." << static_cast<int>(ip.octets_[3]);

    return os;
}