#include "../include/Selection.h"

#include <stdexcept>
#include <utility>

Selection::Selection(const Selection &other)
    : items_(other.capacity_ ? std::make_unique<std::weak_ptr<ComplexNumber>[]>(
                                   other.capacity_)
                             : nullptr),
      size_(other.size_), capacity_(other.capacity_)
{
    for (std::size_t i = 0; i < size_; ++i) {
        items_[i] = other.items_[i];
    }
}

Selection::Selection(Selection &&other) noexcept
    : items_(std::move(other.items_)), size_(other.size_), capacity_(other.capacity_)
{
    other.size_ = 0;
    other.capacity_ = 0;
}

Selection &Selection::operator=(const Selection &other)
{
    if (this != &other)
    {
        Selection copy(other);
        *this = std::move(copy);
    }
    return *this;
}

Selection &Selection::operator=(Selection &&other) noexcept
{
    if (this != &other)
    {
        items_ = std::move(other.items_);
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

void Selection::push(const std::weak_ptr<ComplexNumber> &value)
{
    if (size_ == capacity_)
    {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    items_[size_++] = value;
}

void Selection::reserve(std::size_t new_capacity)
{
    auto new_items = std::make_unique<std::weak_ptr<ComplexNumber>[]>(new_capacity);
    for (std::size_t i = 0; i < size_; ++i)
    {
        new_items[i] = std::move(items_[i]);
    }
    items_ = std::move(new_items);
    capacity_ = new_capacity;
}

std::size_t Selection::size() const noexcept { return size_; }
std::size_t Selection::capacity() const noexcept { return capacity_; }
bool Selection::empty() const noexcept { return size_ == 0; }

const std::weak_ptr<ComplexNumber> &Selection::operator[](std::size_t index) const
{
    if (index >= size_)
        throw std::out_of_range("Selection index out of range");
    return items_[index];
}

std::weak_ptr<ComplexNumber> &Selection::operator[](std::size_t index)
{
    if (index >= size_)
        throw std::out_of_range("Selection index out of range");
    return items_[index];
}
