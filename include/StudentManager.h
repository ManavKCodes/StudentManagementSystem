#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "Student.h"

#include <map>
#include <string>
#include <unordered_map>
#include <vector>

class StudentManager {
private:
    std::vector<Student> students;
    std::unordered_map<int, std::size_t> studentIndexByID;

    void rebuildIndex();
    static std::string trim(const std::string& value);
    static std::vector<std::string> splitCSVLine(const std::string& line);

public:
    bool addStudent(const Student& student);
    bool deleteStudent(int studentID);
    bool updateStudent(const Student& student);

    Student* searchStudentByID(int studentID);
    const Student* searchStudentByID(int studentID) const;
    std::vector<Student> searchStudentByName(const std::string& name) const;

    void displayAllStudents() const;
    void sortStudentsByCGPA(bool descending = true);
    void sortStudentsByName(bool ascending = true);

    bool loadData(const std::string& filePath);
    bool saveData(const std::string& filePath) const;

    const std::vector<Student>& getStudents() const;

    double getAverageCGPA() const;
    double getHighestCGPA() const;
    double getLowestCGPA() const;
    std::size_t countStudentsAboveCGPA(double threshold) const;
    std::size_t countStudentsBelowAttendance(double threshold) const;
    std::size_t countStudentsWithAttendanceAbove(double threshold) const;
    std::map<std::string, int> getBranchWiseCount() const;
    std::vector<Student> getTopNStudentsByCGPA(std::size_t count) const;
    std::vector<Student> getScholarshipEligibleStudents() const;
    std::vector<Student> getPlacementEligibleStudents() const;
    std::vector<Student> getAttendanceWarningList(double threshold = 75.0) const;
};

#endif
