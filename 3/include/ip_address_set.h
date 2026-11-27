#pragma once

#include "ip_address.h"
#include <cstddef>
#include <iostream>

class IPAddressSet {
private:
    IPAddress *data_;
    std::size_t size_;
    std::size_t capacity_;

    std::size_t binary_search(const IPAddress &ip) const;

    void reserve(std::size_t new_capacity);

    void swap(IPAddressSet &other) noexcept;

public:
    IPAddressSet();
    IPAddressSet(const IPAddressSet &other);
    IPAddressSet(IPAddressSet &&other) noexcept;

    IPAddressSet &operator=(const IPAddressSet &other);
    IPAddressSet &operator=(IPAddressSet &&other) noexcept;

    ~IPAddressSet();

    bool add(const IPAddress &ip);
    bool remove(const IPAddress &ip);
    bool contains(const IPAddress &ip) const;

    bool operator()(const IPAddress &ip) const;

    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;

    const IPAddress &operator[](std::size_t index) const;

    IPAddressSet &operator+=(const IPAddress &ip);
    IPAddressSet &operator-=(const IPAddress &ip);

    IPAddressSet operator|(const IPAddressSet &other) const;
    IPAddressSet operator&(const IPAddressSet &other) const;
    IPAddressSet operator-(const IPAddressSet &other) const;

    bool operator==(const IPAddressSet &other) const;
    bool operator!=(const IPAddressSet &other) const;

    friend std::ostream &operator<<(std::ostream &os, const IPAddressSet &set);
};