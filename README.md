# Student Management System

A complete C++17, OOP-based Student Management System that helps administrators manage student records, academic performance, attendance, and reporting in a clean modular architecture.

## Project Overview

This project reads student records from a CSV file, allows CRUD operations from a menu-driven interface, and generates academic reports with analytics such as leaderboard rankings, branch-wise counts, and attendance warnings.

The design is intentionally practical and resume-friendly, with separate headers, source files, file handling, STL-based data management, and structured reporting.

## Features

- Add, delete, update, and search student records
- Search by student ID and partial name match
- Display all records in a formatted table
- Sort students by CGPA or name
- Load and save CSV data automatically
- Generate detailed academic reports
- View statistics dashboard
- Scholarship eligibility checker
- Placement eligibility checker
- Top 5 leaderboard
- Branch-wise analytics
- Attendance warning list

## OOP Concepts Used

- **Encapsulation:** Student data is private and accessed through getters/setters.
- **Constructors:** Default and parameterized constructors initialize objects safely.
- **Abstraction:** Manager and report classes expose clear operations and hide implementation details.
- **Modularity:** Each class is split into its own header and source file.
- **Separation of Concerns:** Data storage, record management, reporting, and UI flow are kept separate.

## STL Concepts Used

- `vector` stores all student records.
- `unordered_map` provides fast lookup by student ID.
- `map` stores branch-wise analytics in sorted order.
- `sort` and custom comparators power ranking and ordering features.
- `count_if`, `transform`, and other STL algorithms support clean analytics.

## File Handling Implementation

- Student data is loaded from `data/students.csv`
- Every add/update/delete operation can be persisted back to the CSV file
- The report generator writes analytics to `reports/student_report.txt`

## Project Structure

```text
StudentManagementSystem/
├── include/
│   ├── Student.h
│   ├── StudentManager.h
│   ├── ReportGenerator.h
├── src/
│   ├── main.cpp
│   ├── Student.cpp
│   ├── StudentManager.cpp
│   ├── ReportGenerator.cpp
├── data/
│   ├── students.csv
├── reports/
│   ├── student_report.txt
├── README.md
└── Makefile
```

## How to Compile

From the project root:

```bash
make
```

Manual compilation:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Student.cpp src/StudentManager.cpp src/ReportGenerator.cpp -o student_management
```

Run the program:

```bash
./student_management
```

On Windows PowerShell:

```powershell
.\student_management.exe
```

## Statistics Dashboard

The dashboard displays:

- Total students
- Average CGPA
- Highest CGPA
- Lowest CGPA
- Students above 8 CGPA
- Students below 75% attendance
- Branch-wise student count

## Future Enhancements

- Add a database backend
- Add login roles for admins and faculty
- Add export to PDF/Excel
- Add GPA-to-grade conversion
- Add course registration and timetable modules
- Add unit tests for core manager functions
- Build a GUI version for desktop use
