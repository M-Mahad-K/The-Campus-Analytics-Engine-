#ifndef REPORTS_H
#define REPORTS_H

#include <string>

void printMeritList();
void printAttendanceDefaulters();
void printFeeDefaulters(const std::string &today);
void printSemesterResult(int semester);
void printDepartmentSummary();
bool exportReportToFile(int reportChoice, const std::string &filename);

#endif
