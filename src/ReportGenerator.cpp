#include "ReportGenerator.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>

bool ReportGenerator::generateReport(const StudentManager& manager,
                                     const std::string& outputPath) const {
    try {
        std::ofstream reportFile(outputPath);
        if (!reportFile.is_open()) {
            std::cerr << "Unable to open report file: " << outputPath << '\n';
            return false;
        }

        const auto& students = manager.getStudents();
        const auto branchCounts = manager.getBranchWiseCount();
        const auto topStudents = manager.getTopNStudentsByCGPA(5);
        const auto scholarship = manager.getScholarshipEligibleStudents();
        const auto placement = manager.getPlacementEligibleStudents();
        const auto attendanceWarnings = manager.getAttendanceWarningList(75.0);

        reportFile << "Student Management System Report\n";
        reportFile << "================================\n\n";
        reportFile << "Total Students: " << students.size() << '\n';
        reportFile << "Average CGPA  : " << std::fixed << std::setprecision(2)
                   << manager.getAverageCGPA() << '\n';
        reportFile << "Highest CGPA  : " << std::fixed << std::setprecision(2)
                   << manager.getHighestCGPA() << '\n';
        reportFile << "Lowest CGPA   : " << std::fixed << std::setprecision(2)
                   << manager.getLowestCGPA() << '\n';
        reportFile << "Students Above 8 CGPA : " << manager.countStudentsAboveCGPA(8.0) << '\n';
        reportFile << "Students Below 75% Attendance : "
                   << manager.countStudentsBelowAttendance(75.0) << "\n\n";

        reportFile << "Branch-wise Student Count\n";
        reportFile << "-------------------------\n";
        for (const auto& entry : branchCounts) {
            reportFile << entry.first << " : " << entry.second << '\n';
        }

        reportFile << "\nTop 5 Students Leaderboard\n";
        reportFile << "--------------------------\n";
        for (std::size_t i = 0; i < topStudents.size(); ++i) {
            reportFile << (i + 1) << ". " << topStudents[i].getName()
                       << " | ID: " << topStudents[i].getStudentID()
                       << " | CGPA: " << std::fixed << std::setprecision(2)
                       << topStudents[i].getCGPA()
                       << " | Attendance: " << topStudents[i].getAttendancePercentage() << "%\n";
        }

        reportFile << "\nScholarship Eligible Students\n";
        reportFile << "-----------------------------\n";
        for (const Student& student : scholarship) {
            reportFile << student.getStudentID() << " | " << student.getName()
                       << " | CGPA: " << student.getCGPA()
                       << " | Attendance: " << student.getAttendancePercentage() << "%\n";
        }

        reportFile << "\nPlacement Eligible Students\n";
        reportFile << "---------------------------\n";
        for (const Student& student : placement) {
            reportFile << student.getStudentID() << " | " << student.getName()
                       << " | CGPA: " << student.getCGPA()
                       << " | Attendance: " << student.getAttendancePercentage() << "%\n";
        }

        reportFile << "\nAttendance Warning List (< 75%)\n";
        reportFile << "-------------------------------\n";
        for (const Student& student : attendanceWarnings) {
            reportFile << student.getStudentID() << " | " << student.getName()
                       << " | Attendance: " << student.getAttendancePercentage() << "%\n";
        }

        return true;
    } catch (const std::exception& ex) {
        std::cerr << "Error generating report: " << ex.what() << '\n';
        return false;
    }
}
