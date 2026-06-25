#include "filehandler.h"
#include <fstream>

using namespace std;

vector<string> parseCSVLine(const string &line) {
    vector<string> fields;
    string current = "";
    bool inQuotes = false;
    int i;
    for (i = 0; i < (int)line.length(); i++) {
        char ch = line[i];
        if (ch == '"') {
            if (inQuotes && i + 1 < (int)line.length() && line[i + 1] == '"') {
                current += '"';
                i++;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (ch == ',' && !inQuotes) {
            fields.push_back(current);
            current = "";
        } else {
            current += ch;
        }
    }
    fields.push_back(current);
    return fields;
}

string joinCSVRow(const vector<string> &row) {
    string line = "";
    for (int i = 0; i < (int)row.size(); i++) {
        string field = row[i];
        bool quote = false;
        for (int j = 0; j < (int)field.length(); j++) {
            if (field[j] == ',' || field[j] == '"') quote = true;
        }
        if (quote) {
            line += '"';
            for (int j = 0; j < (int)field.length(); j++) {
                if (field[j] == '"') line += "\"\"";
                else line += field[j];
            }
            line += '"';
        } else {
            line += field;
        }
        if (i + 1 < (int)row.size()) line += ",";
    }
    return line;
}

string getHeaderForFile(const string &filename) {
    if (filename == "students.txt") return "roll_no,name,department,semester,cgpa,status";
    if (filename == "courses.txt") return "course_code,course_name,credit_hours,instructor,capacity,enrolled,prerequisite";
    if (filename == "enrollments.txt") return "enrollment_id,roll_no,course_code,semester,enrollment_date,status";
    if (filename == "attendance_log.txt") return "log_id,roll_no,course_code,session_date,status";
    if (filename == "fees.txt") return "fee_id,roll_no,semester,total_fee,amount_paid,due_date,payment_date,payment_method,status";
    if (filename == "grades.txt") return "grade_id,roll_no,course_code,semester,quiz,assignment,mid,final,total,letter";
    return "";
}

vector< vector<string> > readTXT(const string &filename) {
    vector< vector<string> > rows;
    ifstream fin(filename.c_str());
    string line;
    bool first = true;
    while (getline(fin, line)) {
        if (line.length() > 0 && line[line.length() - 1] == '\r') line.erase(line.length() - 1);
        if (first) {
            first = false;
            continue;
        }
        if (line.length() > 0) rows.push_back(parseCSVLine(line));
    }
    fin.close();
    return rows;
}

bool writeTXT(const string &filename, const vector< vector<string> > &rows) {
    ofstream fout(filename.c_str());
    if (!fout) return false;
    string header = getHeaderForFile(filename);
    if (header.length() > 0) fout << header << "\n";
    for (int i = 0; i < (int)rows.size(); i++) fout << joinCSVRow(rows[i]) << "\n";
    fout.close();
    return true;
}

bool appendTXT(const string &filename, const vector<string> &row) {
    ifstream check(filename.c_str());
    bool empty = !check.good() || check.peek() == ifstream::traits_type::eof();
    check.close();
    ofstream fout(filename.c_str(), ios::app);
    if (!fout) return false;
    if (empty) {
        string header = getHeaderForFile(filename);
        if (header.length() > 0) fout << header << "\n";
    }
    fout << joinCSVRow(row) << "\n";
    fout.close();
    return true;
}

vector<string> findRow(const string &filename, int colIndex, const string &value) {
    vector< vector<string> > rows = readTXT(filename);
    for (int i = 0; i < (int)rows.size(); i++) {
        if (colIndex >= 0 && colIndex < (int)rows[i].size() && rows[i][colIndex] == value) return rows[i];
    }
    return vector<string>();
}

bool rowExists(const string &filename, int colIndex, const string &value) {
    vector<string> row = findRow(filename, colIndex, value);
    return row.size() > 0;
}
