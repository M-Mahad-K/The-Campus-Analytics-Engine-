#ifndef FEE_TRACKER_H
#define FEE_TRACKER_H

#include <string>
#include <vector>

bool validDate(const std::string &date);
bool recordPayment(const std::string &roll, int semester, double amount, const std::string &paidDate, const std::string &method);
double computeLateFine(const std::string &roll, int semester);
int daysBetween(const std::string &fromDate, const std::string &toDate);
void generateReceipt(const std::string &roll, int semester);
std::vector< std::vector<std::string> > getDefaulters(const std::string &today);

#endif
