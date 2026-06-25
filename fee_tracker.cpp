#include "fee_tracker.h"
#include "filehandler.h"
#include "student_ops.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

bool validDate(const string &date) {
    if (date.length() != 10 || date[2] != '-' || date[5] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }
    return true;
}

int dateToDays(const string &date) {
    int d = atoi(date.substr(0, 2).c_str());
    int m = atoi(date.substr(3, 2).c_str());
    int y = atoi(date.substr(6, 4).c_str());
    int monthDays[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int days = y * 365 + y / 4 - y / 100 + y / 400;
    for (int i = 1; i < m; i++) {
        days += monthDays[i - 1];
        if (i == 2 && ((y % 400 == 0) || (y % 4 == 0 && y % 100 != 0))) days++;
    }
    return days + d;
}

int daysBetween(const string &fromDate, const string &toDate) {
    if (!validDate(fromDate) || !validDate(toDate)) return 0;
    return dateToDays(toDate) - dateToDays(fromDate);
}

bool recordPayment(const string &roll, int semester, double amount, const string &paidDate, const string &method) {
    if (!validDate(paidDate)) return false;
    vector< vector<string> > rows = readTXT("fees.txt");
    stringstream sem;
    sem << semester;
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() > 8 && rows[i][1] == roll && rows[i][2] == sem.str()) {
            double paid = atof(rows[i][4].c_str()) + amount;
            double total = atof(rows[i][3].c_str());
            stringstream ss;
            ss << fixed << setprecision(0) << paid;
            rows[i][4] = ss.str();
            rows[i][6] = paidDate;
            rows[i][7] = method;
            if (paid >= total) rows[i][8] = daysBetween(rows[i][5], paidDate) > 0 ? "paid_late" : "paid";
            else rows[i][8] = "partial";
            return writeTXT("fees.txt", rows);
        }
    }
    return false;
}

double computeLateFine(const string &roll, int semester) {
    vector< vector<string> > rows = readTXT("fees.txt");
    stringstream sem;
    sem << semester;
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() > 8 && rows[i][1] == roll && rows[i][2] == sem.str()) {
            if (rows[i][6] == "00-00-0000") return 0.0;
            int lateDays = daysBetween(rows[i][5], rows[i][6]);
            if (lateDays <= 0) return 0.0;
            int weeks = lateDays / 7;
            return atof(rows[i][3].c_str()) * 0.02 * weeks;
        }
    }
    return 0.0;
}

void generateReceipt(const string &roll, int semester) {
    vector< vector<string> > rows = readTXT("fees.txt");
    stringstream sem;
    sem << semester;
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() > 8 && rows[i][1] == roll && rows[i][2] == sem.str()) {
            vector<string> student = searchByRoll(roll);
            double total = atof(rows[i][3].c_str());
            double paid = atof(rows[i][4].c_str());
            double fine = computeLateFine(roll, semester);
            cout << setfill('=') << setw(45) << "" << setfill(' ') << "\n";
            cout << "FEE RECEIPT\nStudent: " << (student.size() > 1 ? student[1] : roll) << "\n";
            cout << left << setw(22) << "Tuition Fee" << right << setw(12) << total << "\n";
            cout << left << setw(22) << "Late Fine" << right << setw(12) << fine << "\n";
            cout << left << setw(22) << "Paid" << right << setw(12) << paid << "\n";
            cout << left << setw(22) << "Balance" << right << setw(12) << (total + fine - paid) << "\n";
            cout << setfill('=') << setw(45) << "" << setfill(' ') << "\n";
        }
    }
}

vector< vector<string> > getDefaulters(const string &today) {
    vector< vector<string> > rows = readTXT("fees.txt");
    vector< vector<string> > def;
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i].size() > 8) {
            double total = atof(rows[i][3].c_str());
            double paid = atof(rows[i][4].c_str());
            if (paid < total && daysBetween(rows[i][5], today) > 0) def.push_back(rows[i]);
        }
    }
    for (int i = 0; i < (int)def.size(); i++) {
        for (int j = 0; j + 1 < (int)def.size(); j++) {
            double bal1 = atof(def[j][3].c_str()) - atof(def[j][4].c_str());
            double bal2 = atof(def[j + 1][3].c_str()) - atof(def[j + 1][4].c_str());
            if (bal1 < bal2) {
                vector<string> t = def[j]; def[j] = def[j + 1]; def[j + 1] = t;
            }
        }
    }
    return def;
}
