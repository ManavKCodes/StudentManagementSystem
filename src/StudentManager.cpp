#include "StudentManager.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace {
std::string toLowerCopy(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}
}

void StudentManager::rebuildIndex() {
    studentIndexByID.clear();
    for (std::size_t i = 0; i < students.size(); ++i) {
        studentIndexByID[students[i].getStudentID()] = i;
    }
}

std::string StudentManager::trim(const std::string& value) {
    const std::string whitespace = " \t\r\n";
    const std::size_t start = value.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        return "";
    }
    const std::size_t end = value.find_last_not_of(whitespace);
    return value.substr(start, end - start + 1);
}

std::vector<std::string> StudentManager::splitCSVLine(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;
    while (std::getline(ss, field, ',')) {
        fields.push_back(trim(field));
    }
    return fields;
}

bool StudentManager::addStudent(const Student& student) {
    if (studentIndexByID.find(student.getStudentID()) != studentIndexByID.end()) {
        return false;
    }
    students.push_back(student);
    studentIndexByID[student.getStudentID()] = students.size() - 1;
    return true;
}

bool StudentManager::deleteStudent(int studentID) {
    auto it = studentIndexByID.find(studentID);
    if (it == studentIndexByID.end()) {
        return false;
    }

    students.erase(students.begin() + static_cast<std::ptrdiff_t>(it->second));
    rebuildIndex();
    return true;
}

bool StudentManager::updateStudent(const Student& student) {
    auto it = studentIndexByID.find(student.getStudentID());
    if (it == studentIndexByID.end()) {
        return false;
    }

    students[it->second] = student;
    rebuildIndex();
    return true;
}

Student* StudentManager::searchStudentByID(int studentID) {
    auto it = studentIndexByID.find(studentID);
    if (it == studentIndexByID.end()) {
        return nullptr;
    }
    return &students[it->second];
}

const Student* StudentManager::searchStudentByID(int studentID) const {
    auto it = studentIndexByID.find(studentID);
    if (it == studentIndexByID.end()) {
        return nullptr;
    }
    return &students.at(it->second);
}

std::vector<Student> StudentManager::searchStudentByName(const std::string& name) const {
    std::vector<Student> results;
    const std::string searchKey = toLowerCopy(trim(name));

    for (const Student& student : students) {
        if (toLowerCopy(student.getName()).find(searchKey) != std::string::npos) {
            results.push_back(student);
        }
    }
    return results;
}

void StudentManager::displayAllStudents() const {
    if (students.empty()) {
        std::cout << "No student records available.\n";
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

void StudentManager::sortStudentsByCGPA(bool descending) {
    std::sort(students.begin(), students.end(),
              [descending](const Student& a, const Student& b) {
                  return descending ? a.getCGPA() > b.getCGPA()
                                    : a.getCGPA() < b.getCGPA();
              });
    rebuildIndex();
}

void StudentManager::sortStudentsByName(bool ascending) {
    std::sort(students.begin(), students.end(),
              [ascending](const Student& a, const Student& b) {
                  if (ascending) {
                      return toLowerCopy(a.getName()) < toLowerCopy(b.getName());
                  }
                  return toLowerCopy(a.getName()) > toLowerCopy(b.getName());
              });
    rebuildIndex();
}

bool StudentManager::loadData(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    std::vector<Student> loadedStudents;
    std::string line;
    bool isHeader = true;

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        if (isHeader) {
            isHeader = false;
            continue;
        }

        std::vector<std::string> fields = splitCSVLine(line);
        if (fields.size() != 7) {
            std::cerr << "Skipping invalid student row: " << line << '\n';
            continue;
        }

        try {
            loadedStudents.emplace_back(std::stoi(fields[0]),
                                        fields[1],
                                        fields[2],
                                        std::stoi(fields[3]),
                                        std::stod(fields[4]),
                                        std::stod(fields[5]),
                                        fields[6]);
        } catch (const std::exception& ex) {
            std::cerr << "Skipping row due to parsing error: " << line
                      << " (" << ex.what() << ")\n";
        }
    }

    students = std::move(loadedStudents);
    rebuildIndex();
    return true;
}

bool StudentManager::saveData(const std::string& filePath) const {
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    file << "StudentID,Name,Branch,Semester,CGPA,Attendance,Email\n";
    for (const Student& student : students) {
        file << student.getStudentID() << ','
             << student.getName() << ','
             << student.getBranch() << ','
             << student.getSemester() << ','
             << std::fixed << std::setprecision(2) << student.getCGPA() << ','
             << std::fixed << std::setprecision(2) << student.getAttendancePercentage() << ','
             << student.getEmail() << '\n';
    }
    return true;
}

const std::vector<Student>& StudentManager::getStudents() const {
    return students;
}

double StudentManager::getAverageCGPA() const {
    if (students.empty()) {
        return 0.0;
    }
    double sum = 0.0;
    for (const Student& student : students) {
        sum += student.getCGPA();
    }
    return sum / students.size();
}

double StudentManager::getHighestCGPA() const {
    double highest = 0.0;
    for (const Student& student : students) {
        highest = std::max(highest, student.getCGPA());
    }
    return highest;
}

double StudentManager::getLowestCGPA() const {
    if (students.empty()) {
        return 0.0;
    }
    double lowest = students.front().getCGPA();
    for (const Student& student : students) {
        lowest = std::min(lowest, student.getCGPA());
    }
    return lowest;
}

std::size_t StudentManager::countStudentsAboveCGPA(double threshold) const {
    return static_cast<std::size_t>(std::count_if(students.begin(), students.end(),
        [threshold](const Student& student) { return student.getCGPA() > threshold; }));
}

std::size_t StudentManager::countStudentsBelowAttendance(double threshold) const {
    return static_cast<std::size_t>(std::count_if(students.begin(), students.end(),
        [threshold](const Student& student) { return student.getAttendancePercentage() < threshold; }));
}

std::size_t StudentManager::countStudentsWithAttendanceAbove(double threshold) const {
    return static_cast<std::size_t>(std::count_if(students.begin(), students.end(),
        [threshold](const Student& student) { return student.getAttendancePercentage() > threshold; }));
}

std::map<std::string, int> StudentManager::getBranchWiseCount() const {
    std::map<std::string, int> branchCounts;
    for (const Student& student : students) {
        branchCounts[student.getBranch()]++;
    }
    return branchCounts;
}

std::vector<Student> StudentManager::getTopNStudentsByCGPA(std::size_t count) const {
    std::vector<Student> sortedStudents = students;
    std::sort(sortedStudents.begin(), sortedStudents.end(),
              [](const Student& a, const Student& b) {
                  if (a.getCGPA() != b.getCGPA()) {
                      return a.getCGPA() > b.getCGPA();
                  }
                  return a.getName() < b.getName();
              });

    if (count < sortedStudents.size()) {
        sortedStudents.resize(count);
    }
    return sortedStudents;
}

std::vector<Student> StudentManager::getScholarshipEligibleStudents() const {
    std::vector<Student> eligible;
    for (const Student& student : students) {
        if (student.getCGPA() > 8.0 && student.getAttendancePercentage() > 85.0) {
            eligible.push_back(student);
        }
    }
    return eligible;
}

std::vector<Student> StudentManager::getPlacementEligibleStudents() const {
    std::vector<Student> eligible;
    for (const Student& student : students) {
        if (student.getCGPA() >= 7.0 && student.getAttendancePercentage() >= 75.0) {
            eligible.push_back(student);
        }
    }
    return eligible;
}

std::vector<Student> StudentManager::getAttendanceWarningList(double threshold) const {
    std::vector<Student> warnings;
    for (const Student& student : students) {
        if (student.getAttendancePercentage() < threshold) {
            warnings.push_back(student);
        }
    }
    return warnings;
}
