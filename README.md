# Campus Analytics Engine

C++ Programming Fundamentals project for BS Artificial Intelligence.

## Compile

```bash
g++ main.cpp filehandler.cpp student_ops.cpp course_ops.cpp attendance.cpp grades.cpp fee_tracker.cpp reports.cpp -o campus_analytics
```

## Run

```bash
./campus_analytics
```

On Windows with MinGW:

```bash
campus_analytics.exe
```

## Files

- `main.cpp`: menu system and entry point
- `filehandler.cpp/.h`: CSV-style TXT reading, writing, appending, and searching
- `student_ops.cpp/.h`: add, search, update, soft delete, active list, roll/name validation
- `course_ops.cpp/.h`: enroll, drop, prerequisite check, credit load, enrolled students
- `attendance.cpp/.h`: attendance marking, percentage, shortage list, undo, daily sheet
- `grades.cpp/.h`: marks entry, weighted total, grade, GPA, class statistics, attendance penalty
- `fee_tracker.cpp/.h`: payment recording, manual date arithmetic, late fine, receipt, defaulters
- `reports.cpp/.h`: merit list, attendance defaulters, fee defaulters, result sheet, department summary, export

## Notes

The project uses struct/functions, file I/O, loops, arrays/vectors, nested loops, selection sort and bubble sort. It does not use `algorithm`, `map`, `unordered_map`, `set`, `class`, or `ctime`.
