#include "student_ops.h"
#include "filehandler.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

bool validateRoll(const string &roll) {
    if (roll.length() != 11) return false;
    if (roll.substr(0, 5) != "BSAI-") return false;
    if (roll[7] != '-') return false;
    for (int i = 5; i <= 6; i++) if (roll[i] < '0' || roll[i] > '9') return false;
    for (int i = 8; i <= 10; i++) if (roll[i] < '0' || roll[i] > '9') return false;
    return true;
}

bool validateName(const string &name) {
    if (name.length() == 0) return false;
    for (int i = 0; i < (int)name.length(); i++) {
        if (name[i] >= '0' && name[i] <= '9') return false;
    }
    return true;
}

bool addStudent(const string &roll, const string &name, const string &dept, int semester, double cgpa) {
    if (!validateRoll(roll) || !validateName(name) || cgpa < 0.0 || cgpa > 4.0) return false;
    if (rowExists("students.txt", 0, roll)) return false;
    stringstream ss1, ss2;
    ss1 << semester;
    ss2 << fixed << setprecision(2) << cgpa;
    vector<string> row;
    row.push_back(roll);
    row.push_back(name);
    row.push_back(dept);
    row.push_back(ss1.str());
    row.push_back(ss2.str());
    row.push_back("active");
    return appendTXT("students.txt", row);
}

vector<string> searchByRoll(const string &roll) {
    return findRow("students.txt", 0, roll);
}

vector< vector<string> > searchByName(const string &namePart) {
    vector< vector<string> > rows = readTXT("students.txt");
    vector< vector<string> > ans;
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() > 1 && rows[i][1].find(namePart) != string::npos) ans.push_back(rows[i]);
    }
    return ans;
}

bool updateStudent(const string &roll, int fieldIndex, const string &newValue) {
    if (fieldIndex <= 0) return false;
    vector< vector<string> > rows = readTXT("students.txt");
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() > 0 && rows[i][0] == roll && fieldIndex < (int)rows[i].size()) {
            if (fieldIndex == 1 && !validateName(newValue)) return false;
            rows[i][fieldIndex] = newValue;
            return writeTXT("students.txt", rows);
        }
    }
    return false;
}

bool softDelete(const string &roll) {
    return updateStudent(roll, 5, "inactive");
}

vector< vector<string> > listActiveStudents() {
    vector< vector<string> > rows = readTXT("students.txt");
    vector< vector<string> > active;
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() > 5 && rows[i][5] == "active") active.push_back(rows[i]);
    }
    for (int i = 0; i < (int)active.size(); i++) {
        int minIndex = i;
        for (int j = i + 1; j < (int)active.size(); j++) {
            if (active[j][0] < active[minIndex][0]) minIndex = j;
        }
        vector<string> temp = active[i];
        active[i] = active[minIndex];
        active[minIndex] = temp;
    }
    return active;
}

void printStudentRow(const vector<string> &row) {
    if (row.size() < 6) return;
    cout << left << setw(14) << row[0] << setw(22) << row[1] << setw(28) << row[2]
         << setw(8) << row[3] << setw(8) << row[4] << row[5] << "\n";
}

void searchAsYouType() {
    string prefix = "";
    char ch;
    cout << "Type characters one by one. Enter # to stop.\n";
    while (true) {
        cout << "Current prefix [" << prefix << "] next char: ";
        cin >> ch;
        if (ch == '#') break;
        prefix += ch;
        vector< vector<string> > rows = readTXT("students.txt");
        cout << left << setw(14) << "Roll" << setw(22) << "Name" << setw(28) << "Department"
             << setw(8) << "Sem" << setw(8) << "CGPA" << "Status\n";
        for (int i = 0; i < (int)rows.size(); i++) {
            if (rows[i].size() > 1 && rows[i][1].length() >= prefix.length()
                && rows[i][1].substr(0, prefix.length()) == prefix) {
                printStudentRow(rows[i]);
            }
        }
    }
}
