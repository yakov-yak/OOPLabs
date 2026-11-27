#include "../include/ip_address_set.h"
#include <utility>

// Конструктор по умолчанию
IPAddressSet::IPAddressSet() : data_(nullptr), size_(0), capacity_(0) {}

// Копирующий конструктор
IPAddressSet::IPAddressSet(const IPAddressSet &other) : data_(nullptr), size_(other.size_), capacity_(other.capacity_)
{

    if (capacity_ > 0)
        data_ = new IPAddress[capacity_];

    for (std::size_t i = 0; i < size_; ++i)
        data_[i] = other.data_[i];
}

// Перемещающий конструктор
IPAddressSet::IPAddressSet(IPAddressSet &&other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_)
{

    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

// Копирующее присваивание: copy-and-swap
IPAddressSet &IPAddressSet::operator=(const IPAddressSet &other)
{
    if (this != &other)
    {
        IPAddressSet tmp(other);
        swap(tmp);
    }

    return *this;
}

// Перемещающее присваивание
IPAddressSet &IPAddressSet::operator=(IPAddressSet &&other) noexcept
{
    if (this != &other) {
        delete[] data_;

        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    return *this;
}

// Деструктор
IPAddressSet::~IPAddressSet() { delete[] data_; }

// Обмен ресурсами
void IPAddressSet::swap(IPAddressSet &other) noexcept
{
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

// Изменение вместимости
void IPAddressSet::reserve(std::size_t new_capacity)
{
    if (new_capacity <= capacity_)
        return;

    IPAddress *new_data = new IPAddress[new_capacity];

    for (std::size_t i = 0; i < size_; ++i)
        new_data[i] = data_[i];

    delete[] data_;

    data_ = new_data;
    capacity_ = new_capacity;
}

// Бинарный поиск
// Возвращает индекс элемента или size_, если его нет
std::size_t IPAddressSet::binary_search(const IPAddress &ip) const
{
    std::size_t left = 0;
    std::size_t right = size_;

    while (left < right)
    {
        std::size_t mid = left + (right - left) / 2;

        if (data_[mid] == ip)
            return mid;

        if (data_[mid] < ip)
            left = mid + 1;
        else
            right = mid;
    }

    return size_;
}

// Добавление элемента
bool IPAddressSet::add(const IPAddress &ip)
{
    // валидация не нужна, так как она внутри конструктора IPAddress

    std::size_t pos = 0;

    // Поиск позиции вставки
    while (pos < size_ && data_[pos] < ip)
        ++pos;

    // Элемент уже есть
    if (pos < size_ && data_[pos] == ip)
        return false;

    // Увеличение capacity
    if (size_ == capacity_)
    {
        std::size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
        reserve(new_capacity);
    }

    // Сдвиг элементов вправо
    for (std::size_t i = size_; i > pos; --i)
        data_[i] = data_[i - 1];

    data_[pos] = ip;
    ++size_;

    return true;
}

// Удаление элемента
bool IPAddressSet::remove(const IPAddress &ip)
{
    std::size_t pos = binary_search(ip);

    if (pos == size_)
        return false;

    // Сдвиг элементов влево
    for (std::size_t i = pos; i + 1 < size_; ++i)
        data_[i] = data_[i + 1];

    --size_;

    return true;
}

// Проверка наличия
bool IPAddressSet::contains(const IPAddress &ip) const { return binary_search(ip) != size_; }

bool IPAddressSet::operator()(const IPAddress &ip) const { return contains(ip); }

// Размер
std::size_t IPAddressSet::size() const { return size_; }

// Вместимость
std::size_t IPAddressSet::capacity() const { return capacity_; }

// Проверка пустоты
bool IPAddressSet::empty() const { return size_ == 0; }

// Доступ по индексу
const IPAddress &IPAddressSet::operator[](std::size_t index) const
{
    if (index >= size_)
        throw "Index out of range";

    return data_[index];
}

// Добавление через +=
IPAddressSet &IPAddressSet::operator+=(const IPAddress &ip)
{
    add(ip);
    return *this;
}

// Удаление через -=
IPAddressSet &IPAddressSet::operator-=(const IPAddress &ip)
{
    remove(ip);
    return *this;
}

// Объединение
IPAddressSet IPAddressSet::operator|(const IPAddressSet &other) const
{
    IPAddressSet result(*this);

    for (std::size_t i = 0; i < other.size_; ++i)
        result.add(other.data_[i]);

    return result;
}

// Пересечение
IPAddressSet IPAddressSet::operator&(const IPAddressSet &other) const
{
    IPAddressSet result;

    for (std::size_t i = 0; i < size_; ++i)
        if (other.contains(data_[i]))
            result.add(data_[i]);

    return result;
}

// Разность
IPAddressSet IPAddressSet::operator-(const IPAddressSet &other) const
{
    IPAddressSet result;

    for (std::size_t i = 0; i < size_; ++i)
        if (!other.contains(data_[i]))
            result.add(data_[i]);

    return result;
}

// Сравнение множеств
bool IPAddressSet::operator==(const IPAddressSet &other) const {
    if (size_ != other.size_)
        return false;

    for (std::size_t i = 0; i < size_; ++i)
        if (!(data_[i] == other.data_[i]))
            return false;

    return true;
}

bool IPAddressSet::operator!=(const IPAddressSet &other) const { return !(*this == other); }

// Вывод множества
std::ostream &operator<<(std::ostream &os, const IPAddressSet &set) {
    os << "{ ";

    for (std::size_t i = 0; i < set.size_; ++i) {
        os << set.data_[i];

        if (i + 1 < set.size_)
            os << ", ";
    }

    os << " }";

    return os;
}