#pragma once

#include <memory>
#include <optional>
#include <string>

namespace uni {

using Id = int;

class Student {
    public:
    virtual ~Student() = default;
    const std::string &name() const;
    virtual std::string type() const = 0;
    virtual int tuition_for(int course_price) const = 0;

    protected:
    explicit Student(std::string name);

    private:
    std::string name_;
};

using StudentPtr = std::unique_ptr<const Student>;

class BudgetStudent final : public Student {
    public:
    explicit BudgetStudent(std::string name);
    std::string type() const override;
    int tuition_for(int course_price) const override;
};

class ContractStudent final : public Student {
    public:
    explicit ContractStudent(std::string name);
    std::string type() const override;
    int tuition_for(int course_price) const override;
};

class Course {
    public:
    Course(std::string title, int price);
    const std::string &title() const;
    int price() const;

    private:
    std::string title_;
    int price_;
};

class Enrollment {
    public:
    Enrollment(Id student_id, Id course_id, std::optional<int> grade);
    Id student_id() const;
    Id course_id() const;
    std::optional<int> grade() const;

    private:
    Id student_id_;
    Id course_id_;
    std::optional<int> grade_;
};

} // namespace uni
