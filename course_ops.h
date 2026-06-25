#ifndef COURSE_OPS_H
#define COURSE_OPS_H

#include <string>
#include <vector>

enum EnrollResult {
    ENROLL_SUCCESS,
    STUDENT_NOT_ACTIVE,
    COURSE_NOT_FOUND,
    COURSE_FULL,
    ALREADY_ENROLLED,
    CREDIT_LIMIT_EXCEEDED,
    PREREQUISITE_NOT_PASSED
};

std::string enrollResultText(EnrollResult result);
EnrollResult enrollStudent(const std::string &roll, const std::string &courseCode, int semester);
bool dropCourse(const std::string &roll, const std::string &courseCode, int semester);
int getCreditLoad(const std::string &roll, int semester);
bool checkPrerequisite(const std::string &roll, const std::string &courseCode);
std::vector< std::vector<std::string> > listEnrolledStudents(const std::string &courseCode);
int getCourseCredits(const std::string &courseCode);

#endif
