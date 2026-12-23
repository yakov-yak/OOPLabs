#include "menu.h"

#include <iostream>
#include <memory>

namespace {

auto average_filter(uni::Console &console) {
    const double min = console.number("Минимальный балл (2–5)");
    const double max = console.number("Максимальный балл (2–5)");
    return std::make_unique<uni::ByAverage>(min, max);
}

auto course_filter(uni::Console &console, const uni::UniversityQueries &queries) {
    const uni::Id id = console.integer("ID курса");
    queries.course(id);
    return std::make_unique<uni::ByCourse>(id);
}

} // namespace

int main() {
    using namespace uni;

    MapRepository<StudentPtr> students;
    MapRepository<Course> courses;
    MapRepository<Enrollment> enrollments;
    UniversityCommands commands(students, courses, enrollments, students, courses, enrollments);
    const UniversityQueries queries(students, courses, enrollments);
    Console console(std::cin, std::cout);

    const StudentOptions types{
        {"Бюджетный", [&] { return std::make_unique<BudgetStudent>(console.line("ФИО")); }},
        {"Контрактный", [&] { return std::make_unique<ContractStudent>(console.line("ФИО")); }},
    };
    const SearchOptions criteria{
        {"По среднему баллу", [&] { return average_filter(console); }},
        {"По курсу", [&] { return course_filter(console, queries); }},
    };

    Menu menu(console, commands, queries, types, criteria);
    menu.run();
}
