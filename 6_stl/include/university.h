#pragma once

#include "repository.h"

#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace uni {

struct StudentInfo {
    Id id;
    std::string name;
    std::string type;
    std::optional<double> average;
    long long tuition;
    std::set<Id> courses;
};

class IStudentCriterion {
    public:
    virtual ~IStudentCriterion() = default;
    virtual bool matches(const StudentInfo &student) const = 0;
};

class ByAverage final : public IStudentCriterion {
    public:
    ByAverage(double min, double max);
    bool matches(const StudentInfo &student) const override;

    private:
    double min_;
    double max_;
};

class ByCourse final : public IStudentCriterion {
    public:
    explicit ByCourse(Id course_id);
    bool matches(const StudentInfo &student) const override;

    private:
    Id course_id_;
};

using Filters = std::vector<std::unique_ptr<const IStudentCriterion>>;

class UniversityQueries {
    public:
    UniversityQueries(const ITableReader<StudentPtr> &students, const ITableReader<Course> &courses,
                      const ITableReader<Enrollment> &enrollments);

    StudentInfo student(Id id) const;
    std::vector<Id> course_ids() const;
    std::vector<Id> enrollment_ids() const;
    const Course &course(Id id) const;
    const Enrollment &enrollment(Id id) const;
    std::vector<StudentInfo> select(const Filters &filters = {}) const;
    std::size_t count(const Filters &filters) const;
    std::optional<double> average() const;
    std::vector<StudentInfo> top(std::size_t n) const;

    private:
    const ITableReader<StudentPtr> &students_;
    const ITableReader<Course> &courses_;
    const ITableReader<Enrollment> &enrollments_;

    std::vector<StudentInfo> summaries() const;
};

enum class Edit { Add, Update };

class UniversityCommands {
    public:
    UniversityCommands(const ITableReader<StudentPtr> &students, const ITableReader<Course> &courses,
                       const ITableReader<Enrollment> &enrollments, ITableWriter<StudentPtr> &student_writer,
                       ITableWriter<Course> &course_writer, ITableWriter<Enrollment> &enrollment_writer);

    void save_student(Id id, StudentPtr student, Edit edit = Edit::Add);
    void save_course(Id id, Course course, Edit edit = Edit::Add);
    void save_enrollment(Id id, Enrollment enrollment, Edit edit = Edit::Add);
    void remove_student(Id id);
    void remove_course(Id id);
    void remove_enrollment(Id id);
    void remove_students(const std::set<Id> &ids);

    private:
    const ITableReader<StudentPtr> &students_;
    const ITableReader<Course> &courses_;
    const ITableReader<Enrollment> &enrollments_;
    ITableWriter<StudentPtr> &student_writer_;
    ITableWriter<Course> &course_writer_;
    ITableWriter<Enrollment> &enrollment_writer_;
};

} // namespace uni
