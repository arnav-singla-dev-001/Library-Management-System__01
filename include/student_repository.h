#ifndef STUDENT_REPOSITORY_H
#define STUDENT_REPOSITORY_H

#include "student.h"
#include <vector>

class StudentRepository
{
public:
    static std::vector<Student> getAll();

    static bool findByRoll(int roll, Student &result);

    static bool add(const Student &student);

    static bool update(int roll, const Student &updatedStudent);

    static bool remove(int roll);
};

#endif