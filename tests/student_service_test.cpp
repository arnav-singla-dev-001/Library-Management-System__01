#include "../include/student_service.h"
#include <iostream>

using namespace std;

int main()
{
    char name[] = "ServiceStudent";
    char cls[] = "CSE";

    Student s1(201, name, cls);

    cout << "Adding student: " << StudentService::addStudent(s1) << endl;

    Student result;

    cout << "Finding student: " << StudentService::findStudent(201, result) << endl;

    cout << "Total students: " << StudentService::getAllStudents().size() << endl;

    char newName[] = "UpdatedStudent";
    char newCls[] = "ECE";

    Student updatedStudent(201, newName, newCls);

    cout << "Updating student: " << StudentService::updateStudent(201, updatedStudent) << endl;

    cout << "Deleting student: " << StudentService::deleteStudent(201) << endl;

    cout << "Finding after deletion: " << StudentService::findStudent(201, result) << endl;

    cout << "Invalid roll test: " << StudentService::addStudent(Student(-1, name, cls)) << endl;

    return 0;
}