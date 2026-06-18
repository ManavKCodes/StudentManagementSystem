#include "Student.h"

#include <iomanip>

Student::Student()
    : studentID(0),
      name("Unknown"),
      branch("Unknown"),
      semester(0),
      cgpa(0.0),
      attendancePercentage(0.0),
      email("Unknown") {}

Student::Student(int studentID,
                 const std::string& name,
                 const std::string& branch,
                 int semester,
                 double cgpa,
                 double attendancePercentage,
                 const std::string& email)
    : studentID(studentID),
      name(name),
      branch(branch),
      semester(semester),
      cgpa(cgpa),
      attendancePercentage(attendancePercentage),
      email(email) {}

int Student::getStudentID() const { return studentID; }
std::string Student::getName() const { return name; }
std::string Student::getBranch() const { return branch; }
int Student::getSemester() const { return semester; }
double Student::getCGPA() const { return cgpa; }
double Student::getAttendancePercentage() const { return attendancePercentage; }
std::string Student::getEmail() const { return email; }

void Student::setName(const std::string& value) { name = value; }
void Student::setBranch(const std::string& value) { branch = value; }
void Student::setSemester(int value) { semester = value; }
void Student::setCGPA(double value) { cgpa = value; }
void Student::setAttendancePercentage(double value) { attendancePercentage = value; }
void Student::setEmail(const std::string& value) { email = value; }

void Student::displayStudent() const {
    std::cout << std::left
              << std::setw(10) << studentID
              << std::setw(22) << name
              << std::setw(10) << branch
              << std::setw(10) << semester
              << std::setw(10) << std::fixed << std::setprecision(2) << cgpa
              << std::setw(14) << std::fixed << std::setprecision(2) << attendancePercentage
              << std::setw(30) << email << '\n';
}
