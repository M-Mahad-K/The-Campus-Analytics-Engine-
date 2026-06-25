#include "attendance.h"
#include "filehandler.h"
#include "course_ops.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

static vector< vector<string> > backupAttendance;
static bool hasBackup = false;

bool markAttendance(const string &courseCode, int semester, const string &date) {
    backupAttendance = readTXT("attendance_log.txt");
    hasBackup = true;
    vector< vector<string> > students = listEnrolledStudents(courseCode);
    vector< vector<string> > current = readTXT("attendance_log.txt");
    for (int i = 0; i < (int)students.size(); i++) {
        char status;
        cout << students[i][0] << " - " << students[i][1] << " (P/A/L): ";
        cin >> status;
        if (status != 'P' && status != 'A' && status != 'L') status = 'A';
        stringstream id;
        id << "L" << (100000 + (int)current.size() + i + 1);
        vector<string> row;
        row.push_back(id.str());
        row.push_back(students[i][0]);
        row.push_back(courseCode);
        row.push_back(date);
        row.push_back(string(1, status));
        appendTXT("attendance_log.txt", row);
    }
    return true;
}

double getAttendancePct(const string &roll, const string &courseCode) {
    vector< vector<string> > rows = readTXT("attendance_log.txt");
    double score = 0.0;
    int total = 0;
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() > 4 && rows[i][1] == roll && rows[i][2] == courseCode) {
            total++;
            if (rows[i][4] == "P") score += 1.0;
            else if (rows[i][4] == "L") score += 0.5;
        }
    }
    if (total == 0) return 100.0;
    return (score / total) * 100.0;
}

vector< vector<string> > getShortageList(const string &courseCode) {
    vector< vector<string> > students = listEnrolledStudents(courseCode);
    vector< vector<string> > shortage;
    for (int i = 0; i < (int)students.size(); i++) {
        if (getAttendancePct(students[i][0], courseCode) < 75.0) shortage.push_back(students[i]);
    }
    return shortage;
}

bool undoLastSession() {
    if (!hasBackup) return false;
    bool ok = writeTXT("attendance_log.txt", backupAttendance);
    hasBackup = false;
    return ok;
}

void printDailySheet(const string &courseCode, const string &date) {
    vector< vector<string> > rows = readTXT("attendance_log.txt");
    cout << left << setw(14) << "Roll" << setw(12) << "Course" << setw(14) << "Date" << "Status\n";
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() > 4 && rows[i][2] == courseCode && rows[i][3] == date) {
            cout << left << setw(14) << rows[i][1] << setw(12) << rows[i][2] << setw(14) << rows[i][3] << rows[i][4] << "\n";
        }
    }
}
