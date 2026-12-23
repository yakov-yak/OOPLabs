#include "domain.h"

#include <stdexcept>
#include <utility>

namespace uni {
namespace {

bool blank(const std::string &text) { return text.find_first_not_of(" \t\r\n") == std::string::npos; }

} // namespace

Student::Student(std::string name) : name_(std::move(name)) {
    if (blank(name_)) {
        throw std::invalid_argument("ФИО студента не может быть пустым.");
    }
}

const std::string &Student::name() const { return name_; }

BudgetStudent::BudgetStudent(std::string name) : Student(std::move(name)) {}
std::string BudgetStudent::type() const { return "Бюджетный"; }
int BudgetStudent::tuition_for(int) const { return 0; }

ContractStudent::ContractStudent(std::string name) : Student(std::move(name)) {}
std::string ContractStudent::type() const { return "Контрактный"; }
int ContractStudent::tuition_for(int course_price) const { return course_price; }

Course::Course(std::string title, int price) : title_(std::move(title)), price_(price) {
    if (blank(title_) || price_ < 0) {
        throw std::invalid_argument("Укажите название курса и неотрицательную стоимость.");
    }
}

const std::string &Course::title() const { return title_; }
int Course::price() const { return price_; }

Enrollment::Enrollment(Id student_id, Id course_id, std::optional<int> grade)
    : student_id_(student_id), course_id_(course_id), grade_(grade) {
    if (student_id_ <= 0 || course_id_ <= 0) {
        throw std::invalid_argument("ID студента и курса должны быть положительными.");
    }
    if (grade_ && (*grade_ < 2 || *grade_ > 5)) {
        throw std::invalid_argument("Оценка должна быть от 2 до 5.");
    }
}

Id Enrollment::student_id() const { return student_id_; }
Id Enrollment::course_id() const { return course_id_; }
std::optional<int> Enrollment::grade() const { return grade_; }

} // namespace uni
