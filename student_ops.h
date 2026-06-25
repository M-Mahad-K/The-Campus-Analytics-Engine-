#ifndef STUDENT_OPS_H
#define STUDENT_OPS_H

#include <string>
#include <vector>

bool validateRoll(const std::string &roll);
bool validateName(const std::string &name);
bool addStudent(const std::string &roll, const std::string &name, const std::string &dept, int semester, double cgpa);
std::vector<std::string> searchByRoll(const std::string &roll);
std::vector< std::vector<std::string> > searchByName(const std::string &namePart);
bool updateStudent(const std::string &roll, int fieldIndex, const std::string &newValue);
bool softDelete(const std::string &roll);
std::vector< std::vector<std::string> > listActiveStudents();
void printStudentRow(const std::vector<std::string> &row);
void searchAsYouType();

#endif
