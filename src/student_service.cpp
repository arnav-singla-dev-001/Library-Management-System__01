#include "../include/student_service.h"
#include "../include/student_repository.h"
#include "../include/issue_repository.h"
#include <cstring>

using namespace std;

vector<Student> StudentService::getAllStudents()
{
    return StudentRepository::getAll();
}

bool StudentService::findStudent(int roll, Student &result)
{
    if (roll <= 0)
        return false;

    return StudentRepository::findByRoll(roll, result);
}

bool StudentService::addStudent(const Student &student)
{
    if (student.getRoll() <= 0)
        return false;

    return StudentRepository::add(student);
}

bool StudentService::updateStudent(int roll, const Student &updatedStudent)
{
    if (roll <= 0 || updatedStudent.getRoll() != roll)
        return false;

    return StudentRepository::update(roll, updatedStudent);
}

bool StudentService::deleteStudent(int roll)
{
    if (roll <= 0)
        return false;

    std::vector<Issue> issues = IssueRepository::getAll();

    for (const Issue &issue : issues)
    {
        if (issue.getStudentId() == roll &&
            strcmp(issue.getReturnDate(), "-----") == 0)
        {
            return false;
        }
    }

    return StudentRepository::remove(roll);
}