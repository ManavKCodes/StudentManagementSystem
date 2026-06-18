#include "ReportGenerator.h"
#include "StudentManager.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

namespace {
std::string trim(const std::string& value) {
    const std::string whitespace = " \t\r\n";
    const std::size_t start = value.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        return "";
    }
    const std::size_t end = value.find_last_not_of(whitespace);
    return value.substr(start, end - start + 1);
}

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int value;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid number. Try again.\n";
    }
}

double readDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        double value;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid number. Try again.\n";
    }
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return trim(value);
}

void printStudentList(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No matching records found.\n";
        return;
    }

    std::cout << std::left
              << std::setw(10) << "ID"
              << std::setw(22) << "Name"
              << std::setw(10) << "Branch"
              << std::setw(10) << "Sem"
              << std::setw(10) << "CGPA"
              << std::setw(14) << "Attendance"
              << std::setw(30) << "Email" << '\n';
    std::cout << std::string(96, '-') << '\n';
    for (const Student& student : students) {
        student.displayStudent();
    }
}

void showStatisticsDashboard(const StudentManager& manager) {
    const auto branchCounts = manager.getBranchWiseCount();
    std::cout << "\nStatistics Dashboard\n";
    std::cout << "--------------------\n";
    std::cout << "Total Students            : " << manager.getStudents().size() << '\n';
    std::cout << "Average CGPA              : " << std::fixed << std::setprecision(2)
              << manager.getAverageCGPA() << '\n';
    std::cout << "Highest CGPA              : " << manager.getHighestCGPA() << '\n';
    std::cout << "Lowest CGPA               : " << manager.getLowestCGPA() << '\n';
    std::cout << "Students Above 8 CGPA     : " << manager.countStudentsAboveCGPA(8.0) << '\n';
    std::cout << "Students Below 75% Attend : " << manager.countStudentsBelowAttendance(75.0) << '\n';
    std::cout << "Scholarship Eligible      : " << manager.getScholarshipEligibleStudents().size() << '\n';
    std::cout << "Placement Eligible        : " << manager.getPlacementEligibleStudents().size() << '\n';
    std::cout << "\nBranch-wise Student Count\n";
    for (const auto& entry : branchCounts) {
        std::cout << "  " << entry.first << " : " << entry.second << '\n';
    }
}

void printMenu() {
    std::cout << "\nStudent Management System\n";
    std::cout << "-------------------------\n";
    std::cout << "1. Add Student\n";
    std::cout << "2. Delete Student\n";
    std::cout << "3. Update Student\n";
    std::cout << "4. Search Student by ID\n";
    std::cout << "5. Search Student by Name\n";
    std::cout << "6. Display All Students\n";
    std::cout << "7. Sort by CGPA\n";
    std::cout << "8. Sort by Name\n";
    std::cout << "9. Generate Report\n";
    std::cout << "10. View Statistics Dashboard\n";
    std::cout << "11. Exit\n";
}

Student collectStudentFromUser(int studentID) {
    std::string name = readLine("Name: ");
    std::string branch = readLine("Branch: ");
    int semester = readInt("Semester: ");
    double cgpa = readDouble("CGPA: ");
    double attendance = readDouble("Attendance Percentage: ");
    std::string email = readLine("Email: ");
    return Student(studentID, name, branch, semester, cgpa, attendance, email);
}
}

int main() {
    StudentManager manager;
    ReportGenerator reportGenerator;
    const std::string csvPath = "data/students.csv";

    if (!manager.loadData(csvPath)) {
        std::cout << "Could not load " << csvPath << ". Starting with an empty student list.\n";
    }

    int choice = 0;
    do {
        printMenu();
        std::cout << "Enter your choice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Try again.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: {
                int id = readInt("Student ID: ");
                if (manager.searchStudentByID(id) != nullptr) {
                    std::cout << "Student ID already exists.\n";
                    break;
                }
                Student student = collectStudentFromUser(id);
                if (manager.addStudent(student)) {
                    manager.saveData(csvPath);
                    std::cout << "Student added successfully.\n";
                }
                break;
            }
            case 2: {
                int id = readInt("Enter Student ID to delete: ");
                if (manager.deleteStudent(id)) {
                    manager.saveData(csvPath);
                    std::cout << "Student deleted successfully.\n";
                } else {
                    std::cout << "Student not found.\n";
                }
                break;
            }
            case 3: {
                int id = readInt("Enter Student ID to update: ");
                Student* existing = manager.searchStudentByID(id);
                if (!existing) {
                    std::cout << "Student not found.\n";
                    break;
                }
                std::cout << "Enter new details:\n";
                Student updated = collectStudentFromUser(id);
                if (manager.updateStudent(updated)) {
                    manager.saveData(csvPath);
                    std::cout << "Student updated successfully.\n";
                }
                break;
            }
            case 4: {
                int id = readInt("Enter Student ID to search: ");
                const Student* student = manager.searchStudentByID(id);
                if (student) {
                    std::cout << "\nStudent Details\n";
                    std::cout << "---------------\n";
                    student->displayStudent();
                } else {
                    std::cout << "Student not found.\n";
                }
                break;
            }
            case 5: {
                std::string name = readLine("Enter name to search: ");
                auto results = manager.searchStudentByName(name);
                printStudentList(results);
                break;
            }
            case 6:
                manager.displayAllStudents();
                break;
            case 7:
                manager.sortStudentsByCGPA(true);
                std::cout << "Students sorted by CGPA in descending order.\n";
                break;
            case 8:
                manager.sortStudentsByName(true);
                std::cout << "Students sorted by name in ascending order.\n";
                break;
            case 9:
                if (reportGenerator.generateReport(manager)) {
                    std::cout << "Report generated at reports/student_report.txt\n";
                }
                break;
            case 10:
                showStatisticsDashboard(manager);
                break;
            case 11:
                std::cout << "Exiting application.\n";
                break;
            default:
                std::cout << "Invalid choice. Please select 1 to 11.\n";
        }
    } while (choice != 11);

    return 0;
}
