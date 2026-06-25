#include "course_ops.h"
#include "filehandler.h"
#include "student_ops.h"
#include <sstream>

using namespace std;

string enrollResultText(EnrollResult result) {
    if (result == ENROLL_SUCCESS) return "Enrollment successful";
    if (result == STUDENT_NOT_ACTIVE) return "Student is not active";
    if (result == COURSE_NOT_FOUND) return "Course not found";
    if (result == COURSE_FULL) return "Course capacity is full";
    if (result == ALREADY_ENROLLED) return "Student is already enrolled";
    if (result == CREDIT_LIMIT_EXCEEDED) return "Credit load exceeds 21 hours";
    return "Prerequisite not passed";
}

int getCourseCredits(const string &courseCode) {
    vector<string> course = findRow("courses.txt", 0, courseCode);
    if (course.size() < 3) return 0;
    return atoi(course[2].c_str());
}

int getCreditLoad(const string &roll, int semester) {
    vector< vector<string> > enrollments = readTXT("enrollments.txt");
    int total = 0;
    stringstream sem;
    sem << semester;
    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() > 5 && enrollments[i][1] == roll && enrollments[i][3] == sem.str()
            && (enrollments[i][5] == "active" || enrollments[i][5] == "enrolled")) {
            total += getCourseCredits(enrollments[i][2]);
        }
    }
    return total;
}

bool checkPrerequisite(const string &roll, const string &courseCode) {
    vector<string> course = findRow("courses.txt", 0, courseCode);
    if (course.size() < 7 || course[6] == "NONE") return true;
    string prereq = course[6];
    vector< vector<string> > grades = readTXT("grades.txt");
    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() > 9 && grades[i][1] == roll && grades[i][2] == prereq && grades[i][9] != "F") return true;
    }
    return false;
}

EnrollResult enrollStudent(const string &roll, const string &courseCode, int semester) {
    vector<string> student = searchByRoll(roll);
    if (student.size() < 6 || student[5] != "active") return STUDENT_NOT_ACTIVE;
    vector<string> course = findRow("courses.txt", 0, courseCode);
    if (course.size() < 7) return COURSE_NOT_FOUND;
    vector< vector<string> > enrollments = readTXT("enrollments.txt");
    int activeCount = 0;
    stringstream sem;
    sem << semester;
    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() > 5 && enrollments[i][2] == courseCode
            && (enrollments[i][5] == "active" || enrollments[i][5] == "enrolled")) activeCount++;
        if (enrollments[i].size() > 5 && enrollments[i][1] == roll && enrollments[i][2] == courseCode
            && enrollments[i][3] == sem.str() && (enrollments[i][5] == "active" || enrollments[i][5] == "enrolled")) return ALREADY_ENROLLED;
    }
    if (activeCount >= atoi(course[4].c_str())) return COURSE_FULL;
    if (getCreditLoad(roll, semester) + atoi(course[2].c_str()) > 21) return CREDIT_LIMIT_EXCEEDED;
    if (!checkPrerequisite(roll, courseCode)) return PREREQUISITE_NOT_PASSED;
    stringstream id;
    id << "E" << (1000 + (int)enrollments.size() + 1);
    vector<string> row;
    row.push_back(id.str());
    row.push_back(roll);
    row.push_back(courseCode);
    row.push_back(sem.str());
    row.push_back("25-06-2026");
    row.push_back("active");
    appendTXT("enrollments.txt", row);
    return ENROLL_SUCCESS;
}

bool dropCourse(const string &roll, const string &courseCode, int semester) {
    vector< vector<string> > attendance = readTXT("attendance_log.txt");
    for (int i = 0; i < (int)attendance.size(); i++) {
        if (attendance[i].size() > 3 && attendance[i][1] == roll && attendance[i][2] == courseCode) return false;
    }
    vector< vector<string> > enrollments = readTXT("enrollments.txt");
    stringstream sem;
    sem << semester;
    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() > 5 && enrollments[i][1] == roll && enrollments[i][2] == courseCode
            && enrollments[i][3] == sem.str()) {
            enrollments[i][5] = "dropped";
            return writeTXT("enrollments.txt", enrollments);
        }
    }
    return false;
}

vector< vector<string> > listEnrolledStudents(const string &courseCode) {
    vector< vector<string> > enrollments = readTXT("enrollments.txt");
    vector< vector<string> > students;
    for (int i = 0; i < (int)enrollments.size(); i++) {
        if (enrollments[i].size() > 5 && enrollments[i][2] == courseCode
            && (enrollments[i][5] == "active" || enrollments[i][5] == "enrolled")) {
            vector<string> student = searchByRoll(enrollments[i][1]);
            if (student.size() > 0) students.push_back(student);
        }
    }
    return students;
}
