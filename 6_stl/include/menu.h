#pragma once

#include "university.h"

#include <functional>
#include <istream>
#include <memory>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

namespace uni {

class Console {
    public:
    Console(std::istream &input, std::ostream &output);
    std::string line(std::string_view prompt);
    int integer(std::string_view prompt);
    double number(std::string_view prompt);
    std::ostream &out();

    private:
    std::istream &input_;
    std::ostream &output_;
};

template <class T> struct Option {
    std::string label;
    std::function<T()> create;
};

using StudentOptions = std::vector<Option<StudentPtr>>;
using SearchOptions = std::vector<Option<std::unique_ptr<const IStudentCriterion>>>;

class Menu {
    public:
    Menu(Console &console, UniversityCommands &commands, const UniversityQueries &queries, const StudentOptions &types,
         const SearchOptions &criteria);
    void run();

    private:
    enum class Table { Students = 1, Courses, Enrollments };

    Console &console_;
    std::ostream &out_;
    UniversityCommands &commands_;
    const UniversityQueries &queries_;
    const StudentOptions &types_;
    const SearchOptions &criteria_;

    void manage(Table table);
    void list(Table table);
    void show(Table table, Id id);
    void save(Table table, Id id, Edit edit);
    void remove(Table table, Id id);
    Filters read_filters();
    void print_student(const StudentInfo &student);
    void print_students(const std::vector<StudentInfo> &students);
    void remove_matching();
};

} // namespace uni
