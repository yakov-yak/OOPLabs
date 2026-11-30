#include "../include/body_collection.h"

#include <stdexcept>
#include <utility>

BodyCollection::BodyCollection(): data(nullptr), count(0), capacity(0) {}

BodyCollection::~BodyCollection()
{
    for (std::size_t i = 0; i < count; ++i)
        delete data[i];

    delete[] data;
}

BodyCollection::BodyCollection(const BodyCollection& other)
    : data(nullptr), count(0), capacity(0)
{

    if (other.count == 0)
        return;

    data = new CelestialBody*[other.count]{};
    capacity = other.count;

    try
    {
        for (; count < other.count; ++count)
            data[count] = other.data[count]->clone();
    }
    catch (...)
    {
        for (std::size_t i = 0; i < count; ++i)
            delete data[i];

        delete[] data;
        throw;
    }
}

BodyCollection::BodyCollection(BodyCollection&& other) noexcept
    : data(other.data),
      count(other.count),
      capacity(other.capacity)
      {

    other.data = nullptr;
    other.count = 0;
    other.capacity = 0;
}

void BodyCollection::swap(BodyCollection& other) noexcept
{
    std::swap(data, other.data);
    std::swap(count, other.count);
    std::swap(capacity, other.capacity);
}

BodyCollection& BodyCollection::operator=(const BodyCollection& other)
    {

    if (this != &other) {
        BodyCollection temp(other);
        swap(temp);
    }

    return *this;
}

BodyCollection& BodyCollection::operator=(BodyCollection&& other) noexcept
    {

    if (this != &other)
    {
        BodyCollection temp(std::move(other));
        swap(temp);
    }

    return *this;
}

void BodyCollection::reserve(std::size_t newCapacity)
{
    if (newCapacity <= capacity)
        return;

    CelestialBody** newData = new CelestialBody*[newCapacity]{};

    for (std::size_t i = 0; i < count; ++i)
        newData[i] = data[i];

    delete[] data;

    data = newData;
    capacity = newCapacity;
}

void BodyCollection::add(const CelestialBody& body)
{
    if (count == capacity)
        reserve(capacity == 0 ? 2 : capacity * 2);

    CelestialBody* copy = body.clone();

    data[count++] = copy;
}

void BodyCollection::remove(std::size_t index)
{
    if (index >= count)
        throw std::out_of_range("Invalid index");

    delete data[index];

    for (std::size_t i = index; i + 1 < count; ++i)
        data[i] = data[i + 1];

    --count;
    data[count] = nullptr;
}

std::size_t BodyCollection::size() const {return count;}

double BodyCollection::totalMetric() const
{
    double sum = 0.0;

    for (std::size_t i = 0; i < count; ++i)
        sum += data[i]->metric();

    return sum;
}

CelestialBody& BodyCollection::operator[](std::size_t index)
{
    if (index >= count)
        throw std::out_of_range("Invalid index");

    return *data[index];
}

const CelestialBody& BodyCollection::operator[](std::size_t index) const
    {

    if (index >= count)
        throw std::out_of_range("Invalid index");

    return *data[index];
}