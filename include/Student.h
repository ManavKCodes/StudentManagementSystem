#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>

class Student {
private:
    int studentID;
    std::string name;
    std::string branch;
    int semester;
    double cgpa;
    double attendancePercentage;
    std::string email;

public:
    Student();
    Student(int studentID,
            const std::string& name,
            const std::string& branch,
            int semester,
            double cgpa,
            double attendancePercentage,
            const std::string& email);

    int getStudentID() const;
    std::string getName() const;
    std::string getBranch() const;
    int getSemester() const;
    double getCGPA() const;
    double getAttendancePercentage() const;
    std::string getEmail() const;

    void setName(const std::string& value);
    void setBranch(const std::string& value);
    void setSemester(int value);
    void setCGPA(double value);
    void setAttendancePercentage(double value);
    void setEmail(const std::string& value);

    void displayStudent() const;
};

#endif
