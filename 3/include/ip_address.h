#pragma once

#include <iostream>

class IPAddress {
private:
    unsigned octets_[4]; // Октет - 4 байта, так что char

public:
    IPAddress();
    IPAddress(int a, int b, int c, int d);

    bool operator==(const IPAddress &other) const;
    bool operator<(const IPAddress &other) const;

    friend std::ostream &operator<<(std::ostream &os, const IPAddress &ip);
};