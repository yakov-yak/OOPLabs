#pragma once

#include "domain.h"

#include <algorithm>
#include <iterator>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace uni {

template <class T> class ITableReader {
    public:
    virtual ~ITableReader() = default;
    virtual const T &at(Id id) const = 0;
    virtual std::vector<Id> ids() const = 0;
};

template <class T> class ITableWriter {
    public:
    virtual ~ITableWriter() = default;
    virtual void add(Id id, T value) = 0;
    virtual void update(Id id, T value) = 0;
    virtual void erase(Id id) = 0;
};

template <class T> class MapRepository final : public ITableReader<T>, public ITableWriter<T> {
    public:
    const T &at(Id id) const override {
        const auto it = records_.find(id);
        if (it == records_.end()) {
            throw std::out_of_range("Запись с ID " + std::to_string(id) + " не найдена.");
        }
        return it->second;
    }

    std::vector<Id> ids() const override {
        std::vector<Id> result;
        result.reserve(records_.size());
        std::transform(records_.begin(), records_.end(), std::back_inserter(result), [](const auto &row) { return row.first; });
        return result;
    }

    void add(Id id, T value) override {
        if (id <= 0) {
            throw std::invalid_argument("ID должен быть положительным.");
        }
        if (!records_.try_emplace(id, std::move(value)).second) {
            throw std::invalid_argument("Такой ID уже занят.");
        }
    }

    void update(Id id, T value) override {
        const auto it = records_.find(id);
        if (it == records_.end()) {
            throw std::out_of_range("Запись с ID " + std::to_string(id) + " не найдена.");
        }
        it->second = std::move(value);
    }

    void erase(Id id) override {
        if (records_.erase(id) == 0) {
            throw std::out_of_range("Запись с ID " + std::to_string(id) + " не найдена.");
        }
    }

    private:
    std::map<Id, T> records_;
};

} // namespace uni
