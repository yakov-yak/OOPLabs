#pragma once

#include "celestial_body.h"

#include <cstddef>

class BodyCollection {
private:
    CelestialBody** data;
    std::size_t count;
    std::size_t capacity;

    void reserve(std::size_t newCapacity);
    void swap(BodyCollection& other) noexcept;

public:
    BodyCollection();
    ~BodyCollection();

    // Rule of Five
    BodyCollection(const BodyCollection& other);
    BodyCollection(BodyCollection&& other) noexcept;

    BodyCollection& operator=(const BodyCollection& other);
    BodyCollection& operator=(BodyCollection&& other) noexcept;

    void add(const CelestialBody& body);
    void remove(std::size_t index);

    std::size_t size() const;

    double totalMetric() const;

    CelestialBody& operator[](std::size_t index);
    const CelestialBody& operator[](std::size_t index) const;
};