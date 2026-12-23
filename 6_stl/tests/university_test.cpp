#include "menu.h"

#include <gtest/gtest.h>

#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace uni {
namespace {

class UniversityTest : public ::testing::Test {
    protected:
    MapRepository<StudentPtr> students;
    MapRepository<Course> courses;
    MapRepository<Enrollment> enrollments;
    UniversityCommands commands{students, courses, enrollments, students, courses, enrollments};
    const UniversityQueries queries{students, courses, enrollments};

    void SetUp() override {
        commands.save_student(1, std::make_unique<BudgetStudent>("Анна"));
        commands.save_student(2, std::make_unique<ContractStudent>("Иван"));
        commands.save_student(3, std::make_unique<ContractStudent>("Вера"));
        commands.save_course(10, {"Алгоритмы", 12000});
        commands.save_course(20, {"Математика", 8000});
        commands.save_enrollment(101, {1, 10, 5});
        commands.save_enrollment(102, {1, 20, 4});
        commands.save_enrollment(103, {2, 10, 4});
        commands.save_enrollment(104, {2, 20, std::nullopt});
    }
};

TEST(Repository, MissingLookupDoesNotAddRecord) {
    const MapRepository<Course> courses;
    EXPECT_THROW(courses.at(10), std::out_of_range);
    EXPECT_TRUE(courses.ids().empty());
}

TEST(Repository, RejectsInvalidIdAndModificationOfMissingRecord) {
    MapRepository<Course> courses;
    EXPECT_THROW(courses.add(0, {"Алгоритмы", 12000}), std::invalid_argument);
    EXPECT_THROW(courses.update(10, {"Алгоритмы", 12000}), std::out_of_range);
    EXPECT_THROW(courses.erase(10), std::out_of_range);
    EXPECT_TRUE(courses.ids().empty());
}

TEST(Domain, RejectsInvalidFields) {
    EXPECT_THROW(BudgetStudent(" \t"), std::invalid_argument);
    EXPECT_THROW(Course("", 100), std::invalid_argument);
    EXPECT_THROW(Course("Алгоритмы", -1), std::invalid_argument);
    EXPECT_THROW(Enrollment(0, 10, 4), std::invalid_argument);
    EXPECT_THROW(Enrollment(1, 10, 1), std::invalid_argument);
    EXPECT_THROW(Enrollment(1, 10, 6), std::invalid_argument);
}

TEST(Domain, RejectsInvalidCriteria) {
    EXPECT_THROW(ByAverage(5, 4), std::invalid_argument);
    EXPECT_THROW(ByAverage(1, 4), std::invalid_argument);
    EXPECT_THROW(ByAverage(4, 6), std::invalid_argument);
    EXPECT_THROW(ByAverage(std::numeric_limits<double>::quiet_NaN(), 5), std::invalid_argument);
    EXPECT_THROW(ByCourse(0), std::invalid_argument);
}

TEST_F(UniversityTest, FindsAllThreeKindsOfRecords) {
    EXPECT_EQ(queries.student(1).name, "Анна");
    EXPECT_EQ(queries.course(20).title(), "Математика");
    EXPECT_EQ(queries.enrollment(101).student_id(), 1);
    EXPECT_THROW(queries.student(99), std::out_of_range);
    EXPECT_THROW(queries.course(99), std::out_of_range);
    EXPECT_THROW(queries.enrollment(99), std::out_of_range);
}

TEST_F(UniversityTest, TuitionUsesStudentTypeAndUngradedEnrollments) {
    EXPECT_EQ(queries.student(1).tuition, 0);
    EXPECT_EQ(queries.student(2).tuition, 20000);
    EXPECT_EQ(queries.student(3).tuition, 0);
    EXPECT_EQ(queries.student(2).average, 4.0);
    EXPECT_FALSE(queries.student(3).average);
}

TEST_F(UniversityTest, StudentUpdateKeepsEnrollments) {
    commands.save_student(1, std::make_unique<ContractStudent>("Анна Иванова"), Edit::Update);
    EXPECT_EQ(queries.student(1).name, "Анна Иванова");
    EXPECT_EQ(queries.student(1).tuition, 20000);
    EXPECT_EQ(queries.student(1).courses.size(), 2u);
}

TEST_F(UniversityTest, CourseUpdateChangesTuition) {
    commands.save_course(10, {"Программирование", 6000}, Edit::Update);
    EXPECT_EQ(queries.course(10).title(), "Программирование");
    EXPECT_EQ(queries.student(2).tuition, 14000);
}

TEST_F(UniversityTest, EnrollmentUpdateAndDeletionRecalculateGrade) {
    commands.save_enrollment(104, {2, 20, 5}, Edit::Update);
    EXPECT_EQ(queries.student(2).average, 4.5);
    commands.remove_enrollment(103);
    EXPECT_EQ(queries.student(2).average, 5.0);
    EXPECT_EQ(queries.student(2).tuition, 8000);
}

TEST_F(UniversityTest, DuplicateIdsPreserveExistingRows) {
    EXPECT_THROW(commands.save_student(1, std::make_unique<BudgetStudent>("Другое имя")), std::invalid_argument);
    EXPECT_THROW(commands.save_course(20, {"История", 100}), std::invalid_argument);
    EXPECT_THROW(commands.save_enrollment(101, {3, 20, 4}), std::invalid_argument);
    EXPECT_EQ(queries.student(1).name, "Анна");
    EXPECT_EQ(queries.course(20).title(), "Математика");
    EXPECT_EQ(queries.enrollment(101).student_id(), 1);
}

TEST_F(UniversityTest, EnrollmentRequiresExistingStudentAndCourse) {
    EXPECT_THROW(commands.save_enrollment(105, {99, 10, 5}), std::out_of_range);
    EXPECT_THROW(commands.save_enrollment(103, {2, 99, 5}, Edit::Update), std::out_of_range);
    EXPECT_EQ(queries.enrollment(103).course_id(), 10);
    EXPECT_EQ(queries.enrollment_ids().size(), 4u);
}

TEST_F(UniversityTest, DuplicatePairRejectedOnAddAndUpdate) {
    EXPECT_THROW(commands.save_enrollment(105, {2, 20, 5}), std::invalid_argument);
    EXPECT_THROW(commands.save_enrollment(103, {2, 20, 5}, Edit::Update), std::invalid_argument);
    EXPECT_EQ(queries.enrollment(103).course_id(), 10);
}

TEST_F(UniversityTest, AverageFilterIncludesBoundsAndExcludesStudentsWithoutGrades) {
    Filters filters;
    filters.push_back(std::make_unique<ByAverage>(4, 4.5));
    EXPECT_EQ(queries.count(filters), 2u);
    filters.push_back(std::make_unique<ByAverage>(4.5, 4.5));
    const auto result = queries.select(filters);
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result.front().id, 1);
}

TEST_F(UniversityTest, CourseFilterIncludesEnrollmentWithoutGrade) {
    Filters filters;
    filters.push_back(std::make_unique<ByCourse>(20));
    EXPECT_EQ(queries.count(filters), 2u);
    EXPECT_EQ(queries.select(filters).at(1).id, 2);
}

TEST_F(UniversityTest, MultipleCriteriaAreCombinedWithAnd) {
    commands.save_course(30, {"История", 2000});
    commands.save_enrollment(105, {3, 30, 5});
    Filters filters;
    filters.push_back(std::make_unique<ByCourse>(10));
    filters.push_back(std::make_unique<ByAverage>(4.5, 5));
    const auto result = queries.select(filters);
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result.front().id, 1);
    EXPECT_EQ(queries.count(filters), 1u);
}

TEST_F(UniversityTest, UniversityAverageWeightsEachGradedStudentEqually) {
    EXPECT_EQ(queries.average(), 4.25);
    commands.remove_course(10);
    commands.remove_course(20);
    EXPECT_FALSE(queries.average());
    EXPECT_TRUE(queries.top(5).empty());
}

TEST_F(UniversityTest, TopUsesDescendingAverageAndIdForTies) {
    EXPECT_TRUE(queries.top(0).empty());
    EXPECT_EQ(queries.top(10).size(), 2u);
    commands.save_enrollment(104, {2, 20, 5}, Edit::Update);
    const auto ranking = queries.top(2);
    ASSERT_EQ(ranking.size(), 2u);
    EXPECT_EQ(ranking[0].id, 1);
    EXPECT_EQ(ranking[1].id, 2);
}

TEST_F(UniversityTest, StudentDeletionCascadesOnlyToOwnEnrollments) {
    commands.remove_student(1);
    EXPECT_THROW(queries.student(1), std::out_of_range);
    EXPECT_EQ(queries.course_ids().size(), 2u);
    EXPECT_EQ(queries.enrollment_ids(), (std::vector<Id>{103, 104}));
}

TEST_F(UniversityTest, CourseDeletionCascadesOnlyToItsEnrollments) {
    commands.remove_course(10);
    EXPECT_THROW(queries.course(10), std::out_of_range);
    EXPECT_EQ(queries.count({}), 3u);
    EXPECT_EQ(queries.enrollment_ids(), (std::vector<Id>{102, 104}));
}

TEST_F(UniversityTest, BulkDeletionVerifiesIdsBeforeChangingTables) {
    EXPECT_THROW(commands.remove_students({1, 999}), std::out_of_range);
    EXPECT_EQ(queries.count({}), 3u);
    EXPECT_EQ(queries.enrollment_ids().size(), 4u);
}

class HalfPriceStudent final : public Student {
    public:
    explicit HalfPriceStudent(std::string name) : Student(std::move(name)) {}
    std::string type() const override { return "Льготный"; }
    int tuition_for(int price) const override { return price / 2; }
};

class ByTuition final : public IStudentCriterion {
    public:
    bool matches(const StudentInfo &student) const override { return student.tuition > 0; }
};

TEST_F(UniversityTest, MenuSupportsNewStudentTypeAndCriterionThroughRegistration) {
    std::istringstream input("1\n2\n4\n1\nЛев\n0\n3\n2\n105\n4\n10\n5\n0\n4\n1\n0\n0\n");
    std::ostringstream output;
    Console console(input, output);
    const StudentOptions types{
        {"Льготный", [&] { return std::make_unique<HalfPriceStudent>(console.line("ФИО")); }},
    };
    const SearchOptions criteria{
        {"С оплатой", [] { return std::make_unique<ByTuition>(); }},
    };
    Menu menu(console, commands, queries, types, criteria);
    menu.run();
    EXPECT_NE(output.str().find("Лев | Льготный"), std::string::npos);
    EXPECT_NE(output.str().find("6000 руб."), std::string::npos);
    EXPECT_EQ(output.str().find("Анна"), std::string::npos);
    EXPECT_EQ(queries.student(4).tuition, 6000);
}

TEST_F(UniversityTest, MenuBulkDeletionRequiresSelectionAndConfirmation) {
    std::istringstream input("abc\n8\n0\n8\n1\n0\n0\n8\n1\n0\n1\n0\n");
    std::ostringstream output;
    Console console(input, output);
    const StudentOptions types;
    const SearchOptions criteria{
        {"С оплатой", [] { return std::make_unique<ByTuition>(); }},
    };
    Menu menu(console, commands, queries, types, criteria);
    menu.run();
    const auto transcript = output.str();
    EXPECT_NE(transcript.find("Введите число целиком"), std::string::npos);
    EXPECT_NE(transcript.find("нужен хотя бы один критерий"), std::string::npos);
    const auto first_confirmation = transcript.find("Удалить этих студентов?");
    ASSERT_NE(first_confirmation, std::string::npos);
    EXPECT_NE(transcript.find("Удалить этих студентов?", first_confirmation + 1), std::string::npos);
    EXPECT_EQ(queries.count({}), 2u);
    EXPECT_THROW(queries.student(2), std::out_of_range);
    EXPECT_EQ(queries.enrollment_ids(), (std::vector<Id>{101, 102}));
}

} // namespace
} // namespace uni
