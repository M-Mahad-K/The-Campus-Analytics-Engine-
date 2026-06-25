#include "student_ops.h"
#include "course_ops.h"
#include "attendance.h"
#include "grades.h"
#include "fee_tracker.h"
#include "reports.h"
#include "filehandler.h"
#include <iostream>
#include <iomanip>

using namespace std;

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(1000, '\n');
    cin.get();
}

void studentMenu() {
    int choice;
    do {
        cout << "\n--- Student Operations ---\n1. Add student\n2. Search by roll\n3. Search by name\n4. Update field\n5. Soft delete\n6. List active\n7. Search as you type\n0. Back\nChoice: ";
        cin >> choice;
        if (choice == 1) {
            string roll, name, dept; int sem; double cgpa;
            cout << "Roll: "; cin >> roll;
            cin.ignore();
            cout << "Name: "; getline(cin, name);
            cout << "Department: "; getline(cin, dept);
            cout << "Semester: "; cin >> sem;
            cout << "CGPA: "; cin >> cgpa;
            cout << (addStudent(roll, name, dept, sem, cgpa) ? "Added.\n" : "Invalid or duplicate data.\n");
        } else if (choice == 2) {
            string roll; cout << "Roll: "; cin >> roll;
            vector<string> s = searchByRoll(roll);
            if (s.size()) printStudentRow(s); else cout << "Not found.\n";
        } else if (choice == 3) {
            string name; cin.ignore(); cout << "Name contains: "; getline(cin, name);
            vector< vector<string> > rows = searchByName(name);
            for (int i = 0; i < (int)rows.size(); i++) printStudentRow(rows[i]);
        } else if (choice == 4) {
            string roll, value; int field;
            cout << "Roll: "; cin >> roll;
            cout << "Field index (1 name, 2 dept, 3 sem, 4 cgpa, 5 status): "; cin >> field;
            cin.ignore(); cout << "New value: "; getline(cin, value);
            cout << (updateStudent(roll, field, value) ? "Updated.\n" : "Update failed.\n");
        } else if (choice == 5) {
            string roll; cout << "Roll: "; cin >> roll;
            cout << (softDelete(roll) ? "Student made inactive.\n" : "Student not found.\n");
        } else if (choice == 6) {
            vector< vector<string> > rows = listActiveStudents();
            for (int i = 0; i < (int)rows.size(); i++) printStudentRow(rows[i]);
        } else if (choice == 7) {
            searchAsYouType();
        }
    } while (choice != 0);
}

void courseMenu() {
    int choice;
    do {
        cout << "\n--- Course Operations ---\n1. Enroll student\n2. Drop course\n3. Credit load\n4. List enrolled students\n0. Back\nChoice: ";
        cin >> choice;
        if (choice == 1) {
            string roll, code; int sem;
            cout << "Roll: "; cin >> roll; cout << "Course code: "; cin >> code; cout << "Semester: "; cin >> sem;
            cout << enrollResultText(enrollStudent(roll, code, sem)) << "\n";
        } else if (choice == 2) {
            string roll, code; int sem;
            cout << "Roll: "; cin >> roll; cout << "Course code: "; cin >> code; cout << "Semester: "; cin >> sem;
            cout << (dropCourse(roll, code, sem) ? "Dropped.\n" : "Cannot drop or not found.\n");
        } else if (choice == 3) {
            string roll; int sem; cout << "Roll: "; cin >> roll; cout << "Semester: "; cin >> sem;
            cout << "Credit load: " << getCreditLoad(roll, sem) << "\n";
        } else if (choice == 4) {
            string code; cout << "Course code: "; cin >> code;
            vector< vector<string> > rows = listEnrolledStudents(code);
            for (int i = 0; i < (int)rows.size(); i++) printStudentRow(rows[i]);
        }
    } while (choice != 0);
}

void academicMenu() {
    int choice;
    do {
        cout << "\n--- Attendance and Grades ---\n1. Mark attendance\n2. Attendance percent\n3. Shortage list\n4. Undo last attendance session\n5. Daily sheet\n6. Enter marks\n7. Course statistics\n0. Back\nChoice: ";
        cin >> choice;
        if (choice == 1) {
            string code, date; int sem; cout << "Course code: "; cin >> code; cout << "Semester: "; cin >> sem; cout << "Date DD-MM-YYYY: "; cin >> date;
            markAttendance(code, sem, date);
        } else if (choice == 2) {
            string roll, code; cout << "Roll: "; cin >> roll; cout << "Course code: "; cin >> code;
            cout << fixed << setprecision(2) << getAttendancePct(roll, code) << "%\n";
        } else if (choice == 3) {
            string code; cout << "Course code: "; cin >> code;
            vector< vector<string> > rows = getShortageList(code);
            for (int i = 0; i < (int)rows.size(); i++) printStudentRow(rows[i]);
        } else if (choice == 4) {
            cout << (undoLastSession() ? "Undo complete.\n" : "No backup available.\n");
        } else if (choice == 5) {
            string code, date; cout << "Course code: "; cin >> code; cout << "Date: "; cin >> date;
            printDailySheet(code, date);
        } else if (choice == 6) {
            string roll, code; int sem; cout << "Roll: "; cin >> roll; cout << "Course code: "; cin >> code; cout << "Semester: "; cin >> sem;
            cout << (enterMarks(roll, code, sem) ? "Marks saved.\n" : "Invalid marks.\n");
        } else if (choice == 7) {
            string code; cout << "Course code: "; cin >> code;
            Stats s = computeClassState(code);
            cout << "Highest: " << s.highest << " Lowest: " << s.lowest << " Mean: " << s.mean << " Median: " << s.median << "\n";
        }
    } while (choice != 0);
}

void financeMenu() {
    int choice;
    do {
        cout << "\n--- Fee Tracker ---\n1. Record payment\n2. Late fine\n3. Receipt\n4. Fee defaulters\n0. Back\nChoice: ";
        cin >> choice;
        if (choice == 1) {
            string roll, date, method; int sem; double amount;
            cout << "Roll: "; cin >> roll; cout << "Semester: "; cin >> sem; cout << "Amount: "; cin >> amount; cout << "Paid date: "; cin >> date; cout << "Method: "; cin >> method;
            cout << (recordPayment(roll, sem, amount, date, method) ? "Payment recorded.\n" : "Payment failed.\n");
        } else if (choice == 2) {
            string roll; int sem; cout << "Roll: "; cin >> roll; cout << "Semester: "; cin >> sem;
            cout << "Late fine: " << computeLateFine(roll, sem) << "\n";
        } else if (choice == 3) {
            string roll; int sem; cout << "Roll: "; cin >> roll; cout << "Semester: "; cin >> sem;
            generateReceipt(roll, sem);
        } else if (choice == 4) {
            string today; cout << "Today DD-MM-YYYY: "; cin >> today;
            printFeeDefaulters(today);
        }
    } while (choice != 0);
}

void reportMenu() {
    int choice;
    do {
        cout << "\n--- Reports ---\n1. Merit list\n2. Attendance defaulters\n3. Fee defaulters\n4. Semester result\n5. Department summary\n6. Export report\n0. Back\nChoice: ";
        cin >> choice;
        if (choice == 1) printMeritList();
        else if (choice == 2) printAttendanceDefaulters();
        else if (choice == 3) { string d; cout << "Today: "; cin >> d; printFeeDefaulters(d); }
        else if (choice == 4) { int sem; cout << "Semester: "; cin >> sem; printSemesterResult(sem); }
        else if (choice == 5) printDepartmentSummary();
        else if (choice == 6) { int r; string f; cout << "Report 1-4: "; cin >> r; cout << "Output file: "; cin >> f; cout << (exportReportToFile(r, f) ? "Exported.\n" : "Export failed.\n"); }
    } while (choice != 0);
}

int main() {
    int choice;
    do {
        cout << "\n============================================\n";
        cout << "      Campus Analytics Engine - BSAI\n";
        cout << "============================================\n";
        cout << "1. Student module\n2. Course module\n3. Attendance and grades\n4. Fee tracker\n5. Reports\n0. Exit\nChoice: ";
        cin >> choice;
        if (choice == 1) studentMenu();
        else if (choice == 2) courseMenu();
        else if (choice == 3) academicMenu();
        else if (choice == 4) financeMenu();
        else if (choice == 5) reportMenu();
    } while (choice != 0);
    return 0;
}
