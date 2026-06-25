#include "reports.h"
#include "filehandler.h"
#include "student_ops.h"
#include "course_ops.h"
#include "attendance.h"
#include "grades.h"
#include "fee_tracker.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

void printMeritList() {
    vector< vector<string> > rows = listActiveStudents();
    for (int i = 0; i < (int)rows.size(); i++) {
        int maxIndex = i;
        for (int j = i + 1; j < (int)rows.size(); j++) if (atof(rows[j][4].c_str()) > atof(rows[maxIndex][4].c_str())) maxIndex = j;
        vector<string> t = rows[i]; rows[i] = rows[maxIndex]; rows[maxIndex] = t;
    }
    cout << left << setw(6) << "Rank" << setw(14) << "Roll" << setw(24) << "Name" << "CGPA\n";
    for (int i = 0; i < (int)rows.size(); i++) cout << left << setw(6) << i + 1 << setw(14) << rows[i][0] << setw(24) << rows[i][1] << rows[i][4] << "\n";
}

void printAttendanceDefaulters() {
    vector< vector<string> > courses = readTXT("courses.txt");
    cout << left << setw(14) << "Roll" << setw(24) << "Name" << setw(12) << "Course" << "Percent\n";
    for (int i = 0; i < (int)courses.size(); i++) {
        vector< vector<string> > shortage = getShortageList(courses[i][0]);
        for (int j = 0; j < (int)shortage.size(); j++) {
            cout << left << setw(14) << shortage[j][0] << setw(24) << shortage[j][1] << setw(12) << courses[i][0]
                 << fixed << setprecision(2) << getAttendancePct(shortage[j][0], courses[i][0]) << "\n";
        }
    }
}

void printFeeDefaulters(const string &today) {
    vector< vector<string> > rows = getDefaulters(today);
    cout << left << setw(14) << "Roll" << setw(24) << "Name" << setw(14) << "Outstanding" << "Weeks Overdue\n";
    for (int i = 0; i < (int)rows.size(); i++) {
        vector<string> s = searchByRoll(rows[i][1]);
        double bal = atof(rows[i][3].c_str()) - atof(rows[i][4].c_str());
        int weeks = daysBetween(rows[i][5], today) / 7;
        cout << left << setw(14) << rows[i][1] << setw(24) << (s.size() > 1 ? s[1] : "Unknown")
             << setw(14) << bal << weeks << "\n";
    }
}

void printSemesterResult(int semester) {
    vector< vector<string> > students = listActiveStudents();
    vector< vector<string> > courses = readTXT("courses.txt");
    cout << setfill('-') << setw(78) << "" << setfill(' ') << "\n";
    cout << left << setw(14) << "Roll" << setw(22) << "Name" << setw(12) << "Course" << setw(10) << "Grade" << setw(10) << "GPA" << "Att%\n";
    cout << setfill('-') << setw(78) << "" << setfill(' ') << "\n";
    for (int i = 0; i < (int)students.size(); i++) {
        for (int c = 0; c < (int)courses.size(); c++) {
            string grade = "-";
            vector< vector<string> > grades = readTXT("grades.txt");
            for (int g = 0; g < (int)grades.size(); g++) if (grades[g].size() > 9 && grades[g][1] == students[i][0] && grades[g][2] == courses[c][0]) grade = grades[g][9];
            cout << left << setw(14) << students[i][0] << setw(22) << students[i][1] << setw(12) << courses[c][0]
                 << setw(10) << grade << setw(10) << fixed << setprecision(2) << computeGPA(students[i][0], semester)
                 << getAttendancePct(students[i][0], courses[c][0]) << "\n";
        }
    }
}

void printDepartmentSummary() {
    vector< vector<string> > students = readTXT("students.txt");
    vector<string> dept;
    vector<int> count;
    vector<double> totalCgpa;
    vector<int> passCount;
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].size() < 5) continue;
        int index = -1;
        for (int j = 0; j < (int)dept.size(); j++) if (dept[j] == students[i][2]) index = j;
        if (index == -1) {
            dept.push_back(students[i][2]); count.push_back(0); totalCgpa.push_back(0); passCount.push_back(0);
            index = dept.size() - 1;
        }
        count[index]++;
        totalCgpa[index] += atof(students[i][4].c_str());
        if (atof(students[i][4].c_str()) >= 2.0) passCount[index]++;
    }
    cout << left << setw(30) << "Department" << setw(10) << "Count" << setw(12) << "Avg CGPA" << "Pass Rate\n";
    for (int i = 0; i < (int)dept.size(); i++) {
        cout << left << setw(30) << dept[i] << setw(10) << count[i] << setw(12) << fixed << setprecision(2)
             << (totalCgpa[i] / count[i]) << (passCount[i] * 100.0 / count[i]) << "%\n";
    }
}

bool exportReportToFile(int reportChoice, const string &filename) {
    ofstream fout(filename.c_str());
    if (!fout) return false;
    streambuf *old = cout.rdbuf(fout.rdbuf());
    if (reportChoice == 1) printMeritList();
    else if (reportChoice == 2) printAttendanceDefaulters();
    else if (reportChoice == 3) printFeeDefaulters("25-06-2026");
    else if (reportChoice == 4) printDepartmentSummary();
    cout.rdbuf(old);
    fout.close();
    return true;
}
