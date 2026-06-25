#include "grades.h"
#include "filehandler.h"
#include "course_ops.h"
#include "attendance.h"
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;

double bestThreeOfFive(double marks[], int n) {
    if (n <= 0) return 0.0;
    if (n < 3) {
        double sum = 0.0;
        for (int i = 0; i < n; i++) sum += marks[i];
        return sum / n;
    }
    int low1 = 0, low2 = 1;
    if (marks[low2] < marks[low1]) {
        int t = low1; low1 = low2; low2 = t;
    }
    for (int i = 2; i < n; i++) {
        if (marks[i] < marks[low1]) {
            low2 = low1;
            low1 = i;
        } else if (marks[i] < marks[low2]) {
            low2 = i;
        }
    }
    double sum = 0.0;
    for (int i = 0; i < n; i++) if (i != low1 && i != low2) sum += marks[i];
    return sum / (n - 2);
}

double computeWeightedTotal(double quiz, double asgn, double mid, double final_) {
    return quiz * 0.10 + asgn * 0.10 + mid * 0.30 + final_ * 0.50;
}

string getLetterGrade(double total) {
    if (total >= 85) return "A";
    if (total >= 80) return "B+";
    if (total >= 70) return "B";
    if (total >= 65) return "C+";
    if (total >= 60) return "C";
    if (total >= 50) return "D";
    return "F";
}

string applyAttendancePenalty(const string &roll, const string &courseCode, const string &letter) {
    if (getAttendancePct(roll, courseCode) < 75.0) return "F";
    return letter;
}

bool enterMarks(const string &roll, const string &courseCode, int semester) {
    double quizzes[5], asgn[5], mid, final_;
    cout << "Enter 5 quiz marks out of 100: ";
    for (int i = 0; i < 5; i++) cin >> quizzes[i];
    cout << "Enter 5 assignment marks out of 100: ";
    for (int i = 0; i < 5; i++) cin >> asgn[i];
    cout << "Enter mid marks out of 40: ";
    cin >> mid;
    cout << "Enter final marks out of 60: ";
    cin >> final_;
    if (mid < 0 || mid > 40 || final_ < 0 || final_ > 60) return false;
    for (int i = 0; i < 5; i++) if (quizzes[i] < 0 || quizzes[i] > 100 || asgn[i] < 0 || asgn[i] > 100) return false;
    double quizAvg = bestThreeOfFive(quizzes, 5);
    double asgnAvg = bestThreeOfFive(asgn, 5);
    double midPct = (mid / 40.0) * 100.0;
    double finalPct = (final_ / 60.0) * 100.0;
    double total = computeWeightedTotal(quizAvg, asgnAvg, midPct, finalPct);
    string letter = applyAttendancePenalty(roll, courseCode, getLetterGrade(total));
    vector< vector<string> > rows = readTXT("grades.txt");
    stringstream id, sem, q, a, m, f, t;
    id << "G" << (1000 + (int)rows.size() + 1);
    sem << semester;
    q << fixed << setprecision(2) << quizAvg;
    a << fixed << setprecision(2) << asgnAvg;
    m << fixed << setprecision(2) << mid;
    f << fixed << setprecision(2) << final_;
    t << fixed << setprecision(2) << total;
    vector<string> row;
    row.push_back(id.str()); row.push_back(roll); row.push_back(courseCode); row.push_back(sem.str());
    row.push_back(q.str()); row.push_back(a.str()); row.push_back(m.str()); row.push_back(f.str());
    row.push_back(t.str()); row.push_back(letter);
    return appendTXT("grades.txt", row);
}

double gradePoint(const string &letter) {
    if (letter == "A") return 4.0;
    if (letter == "B+") return 3.5;
    if (letter == "B") return 3.0;
    if (letter == "C+") return 2.5;
    if (letter == "C") return 2.0;
    if (letter == "D") return 1.0;
    return 0.0;
}

double computeGPA(const string &roll, int semester) {
    vector< vector<string> > grades = readTXT("grades.txt");
    stringstream sem;
    sem << semester;
    double points = 0.0;
    int credits = 0;
    for (int i = 0; i < (int)grades.size(); i++) {
        if (grades[i].size() > 9 && grades[i][1] == roll && grades[i][3] == sem.str()) {
            int cr = getCourseCredits(grades[i][2]);
            credits += cr;
            points += gradePoint(grades[i][9]) * cr;
        }
    }
    if (credits == 0) return 0.0;
    return points / credits;
}

Stats computeClassState(const string &courseCode) {
    vector< vector<string> > rows = readTXT("grades.txt");
    vector<double> totals;
    for (int i = 0; i < (int)rows.size(); i++) if (rows[i].size() > 8 && rows[i][2] == courseCode) totals.push_back(atof(rows[i][8].c_str()));
    Stats s;
    s.highest = s.lowest = s.mean = s.median = 0.0;
    if (totals.size() == 0) return s;
    s.highest = totals[0];
    s.lowest = totals[0];
    double sum = 0.0;
    for (int i = 0; i < (int)totals.size(); i++) {
        if (totals[i] > s.highest) s.highest = totals[i];
        if (totals[i] < s.lowest) s.lowest = totals[i];
        sum += totals[i];
    }
    s.mean = sum / totals.size();
    for (int i = 0; i < (int)totals.size(); i++) {
        for (int j = 0; j + 1 < (int)totals.size(); j++) {
            if (totals[j] > totals[j + 1]) {
                double t = totals[j]; totals[j] = totals[j + 1]; totals[j + 1] = t;
            }
        }
    }
    int n = totals.size();
    if (n % 2 == 1) s.median = totals[n / 2];
    else s.median = (totals[n / 2 - 1] + totals[n / 2]) / 2.0;
    return s;
}
