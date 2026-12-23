#include "university.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iterator>
#include <map>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace uni {
namespace {

struct Summary {
    long long points = 0;
    std::size_t grades = 0;
    long long tuition = 0;
    std::set<Id> courses;
};

bool matches_all(const Filters &filters, const StudentInfo &student) {
    return std::all_of(filters.begin(), filters.end(), [&](const auto &filter) { return filter->matches(student); });
}

template <class T> void save(ITableWriter<T> &writer, Id id, T value, Edit edit) {
    if (edit == Edit::Add) {
        writer.add(id, std::move(value));
    } else {
        writer.update(id, std::move(value));
    }
}

template <class Predicate>
void remove_enrollments(const ITableReader<Enrollment> &reader, ITableWriter<Enrollment> &writer, Predicate matches) {
    const auto ids = reader.ids();
    std::vector<Id> selected;
    std::copy_if(ids.begin(), ids.end(), std::back_inserter(selected), [&](Id id) { return matches(reader.at(id)); });
    std::for_each(selected.begin(), selected.end(), [&](Id id) { writer.erase(id); });
}

void add_enrollment(Summary &summary, const Enrollment &enrollment, const Student &student, const Course &course) {
    summary.courses.insert(enrollment.course_id());
    summary.tuition += student.tuition_for(course.price());
    if (const auto grade = enrollment.grade()) {
        summary.points += *grade;
        ++summary.grades;
    }
}

StudentInfo make_info(Id id, const Student &student, Summary summary) {
    std::optional<double> average;
    if (summary.grades != 0) {
        average = static_cast<double>(summary.points) / summary.grades;
    }
    return {id, student.name(), student.type(), average, summary.tuition, std::move(summary.courses)};
}

bool has_no_grade(const StudentInfo &student) { return !student.average.has_value(); }

} // namespace

ByAverage::ByAverage(double min, double max) : min_(min), max_(max) {
    if (!std::isfinite(min) || !std::isfinite(max) || min < 2 || max > 5 || min > max) {
        throw std::invalid_argument("Укажите диапазон среднего балла от 2 до 5.");
    }
}

bool ByAverage::matches(const StudentInfo &student) const {
    return student.average && *student.average >= min_ && *student.average <= max_;
}

ByCourse::ByCourse(Id course_id) : course_id_(course_id) {
    if (course_id_ <= 0) {
        throw std::invalid_argument("ID курса должен быть положительным.");
    }
}

bool ByCourse::matches(const StudentInfo &student) const { return student.courses.find(course_id_) != student.courses.end(); }

UniversityQueries::UniversityQueries(const ITableReader<StudentPtr> &students, const ITableReader<Course> &courses,
                                     const ITableReader<Enrollment> &enrollments)
    : students_(students), courses_(courses), enrollments_(enrollments) {}

StudentInfo UniversityQueries::student(Id id) const {
    const Student &person = *students_.at(id);
    Summary summary;
    for (const Id enrollment_id : enrollments_.ids()) {
        const auto &row = enrollments_.at(enrollment_id);
        if (row.student_id() == id) {
            add_enrollment(summary, row, person, courses_.at(row.course_id()));
        }
    }
    return make_info(id, person, std::move(summary));
}

std::vector<Id> UniversityQueries::course_ids() const { return courses_.ids(); }
std::vector<Id> UniversityQueries::enrollment_ids() const { return enrollments_.ids(); }
const Course &UniversityQueries::course(Id id) const { return courses_.at(id); }
const Enrollment &UniversityQueries::enrollment(Id id) const { return enrollments_.at(id); }

std::vector<StudentInfo> UniversityQueries::summaries() const {
    std::map<Id, Summary> by_student;
    for (const Id id : enrollments_.ids()) {
        const auto &row = enrollments_.at(id);
        // Индексация здесь добавляет накопитель при первом зачислении студента.
        add_enrollment(by_student[row.student_id()], row, *students_.at(row.student_id()), courses_.at(row.course_id()));
    }

    const auto ids = students_.ids();
    std::vector<StudentInfo> result;
    result.reserve(ids.size());
    std::transform(ids.begin(), ids.end(), std::back_inserter(result), [&](Id id) {
        const auto it = by_student.find(id);
        if (it == by_student.end()) {
            return make_info(id, *students_.at(id), Summary{});
        }
        return make_info(id, *students_.at(id), std::move(it->second));
    });
    return result;
}

std::vector<StudentInfo> UniversityQueries::select(const Filters &filters) const {
    auto records = summaries();
    if (filters.empty()) {
        return records;
    }
    std::vector<StudentInfo> selected;
    std::copy_if(std::make_move_iterator(records.begin()), std::make_move_iterator(records.end()), std::back_inserter(selected),
                 [&](const StudentInfo &student) { return matches_all(filters, student); });
    return selected;
}

std::size_t UniversityQueries::count(const Filters &filters) const {
    const auto records = summaries();
    return static_cast<std::size_t>(std::count_if(records.begin(), records.end(),
                                                  [&](const StudentInfo &student) { return matches_all(filters, student); }));
}

std::optional<double> UniversityQueries::average() const {
    auto records = summaries();
    records.erase(std::remove_if(records.begin(), records.end(), has_no_grade), records.end());
    if (records.empty()) {
        return std::nullopt;
    }
    const double sum = std::accumulate(records.begin(), records.end(), 0.0,
                                       [](double total, const StudentInfo &student) { return total + *student.average; });
    return sum / records.size();
}

std::vector<StudentInfo> UniversityQueries::top(std::size_t n) const {
    if (n == 0) {
        return {};
    }
    auto records = summaries();
    records.erase(std::remove_if(records.begin(), records.end(), has_no_grade), records.end());
    n = std::min(n, records.size());
    const auto last = records.begin() + static_cast<std::ptrdiff_t>(n);
    std::partial_sort(records.begin(), last, records.end(), [](const StudentInfo &a, const StudentInfo &b) {
        if (a.average == b.average) {
            return a.id < b.id;
        }
        return a.average > b.average;
    });
    records.erase(last, records.end());
    return records;
}

UniversityCommands::UniversityCommands(const ITableReader<StudentPtr> &students, const ITableReader<Course> &courses,
                                       const ITableReader<Enrollment> &enrollments, ITableWriter<StudentPtr> &student_writer,
                                       ITableWriter<Course> &course_writer, ITableWriter<Enrollment> &enrollment_writer)
    : students_(students), courses_(courses), enrollments_(enrollments), student_writer_(student_writer),
      course_writer_(course_writer), enrollment_writer_(enrollment_writer) {}

void UniversityCommands::save_student(Id id, StudentPtr student, Edit edit) {
    if (!student) {
        throw std::invalid_argument("Укажите студента.");
    }
    save(student_writer_, id, std::move(student), edit);
}

void UniversityCommands::save_course(Id id, Course course, Edit edit) { save(course_writer_, id, std::move(course), edit); }

void UniversityCommands::save_enrollment(Id id, Enrollment enrollment, Edit edit) {
    students_.at(enrollment.student_id());
    courses_.at(enrollment.course_id());

    const auto ids = enrollments_.ids();
    const bool duplicate = std::any_of(ids.begin(), ids.end(), [&](Id other_id) {
        const auto &other = enrollments_.at(other_id);
        return other_id != id && other.student_id() == enrollment.student_id() && other.course_id() == enrollment.course_id();
    });
    if (duplicate) {
        throw std::invalid_argument("Студент уже зачислен на этот курс.");
    }
    save(enrollment_writer_, id, std::move(enrollment), edit);
}

void UniversityCommands::remove_student(Id id) { remove_students({id}); }

void UniversityCommands::remove_course(Id id) {
    courses_.at(id);
    remove_enrollments(enrollments_, enrollment_writer_, [id](const Enrollment &row) { return row.course_id() == id; });
    course_writer_.erase(id);
}

void UniversityCommands::remove_enrollment(Id id) { enrollment_writer_.erase(id); }

void UniversityCommands::remove_students(const std::set<Id> &ids) {
    for (Id id : ids) {
        students_.at(id);
    }
    remove_enrollments(enrollments_, enrollment_writer_, [&](const Enrollment &row) { return ids.contains(row.student_id()); });
    for (Id id : ids) {
        student_writer_.erase(id);
    }
}

} // namespace uni
