#ifndef GRADES_H
#define GRADES_H

#include <string>
#include <vector>

struct Stats {
    double highest;
    double lowest;
    double mean;
    double median;
};

bool enterMarks(const std::string &roll, const std::string &courseCode, int semester);
double bestThreeOfFive(double marks[], int n);
double computeWeightedTotal(double quiz, double asgn, double mid, double final_);
std::string getLetterGrade(double total);
double computeGPA(const std::string &roll, int semester);
Stats computeClassState(const std::string &courseCode);
std::string applyAttendancePenalty(const std::string &roll, const std::string &courseCode, const std::string &letter);
double gradePoint(const std::string &letter);

#endif
