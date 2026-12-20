#ifndef STUDENT_SERVICE_H
#define STUDENT_SERVICE_H

#include "student.h"
#include <vector>

class StudentService
{
public:
    static std::vector<Student> getAllStudents();

    static bool findStudent(int roll, Student &result);

    static bool addStudent(const Student &student);

    static bool updateStudent(int roll, const Student &updatedStudent);

    static bool deleteStudent(int roll);
};

#endif