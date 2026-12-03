#pragma once

#include <cstddef>
#include <memory>

class ComplexNumber;

class Selection {
public:
    Selection() noexcept = default;
    Selection(const Selection& other);
    Selection(Selection&& other) noexcept;
    Selection& operator=(const Selection& other);
    Selection& operator=(Selection&& other) noexcept;
    ~Selection() = default;

    void push(const std::weak_ptr<ComplexNumber>& value);
    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;
    const std::weak_ptr<ComplexNumber>& operator[](std::size_t index) const;
    std::weak_ptr<ComplexNumber>& operator[](std::size_t index);

private:
    void reserve(std::size_t new_capacity);

    std::unique_ptr<std::weak_ptr<ComplexNumber>[]> items_;
    std::size_t size_{0};
    std::size_t capacity_{0};
};
