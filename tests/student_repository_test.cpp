#include "../include/student_repository.h"
#include <iostream>

using namespace std;

int main()
{
    char name[] = "TestStudent";
    char cls[] = "CSE";

    Student s1(101, name, cls);

    cout << "Adding: " << StudentRepository::add(s1) << endl;

    Student result;

    cout << "Finding: " << StudentRepository::findByRoll(101, result) << endl;

    cout << "Total students: " << StudentRepository::getAll().size() << endl;

    char newName[] = "UpdatedStudent";
    char newCls[] = "ECE";

    Student updatedStudent(101, newName, newCls);

    cout << "Updating: " << StudentRepository::update(101, updatedStudent) << endl;

    Student updatedResult;

    if (StudentRepository::findByRoll(101, updatedResult))
    {
        cout << "Updated record found successfully." << endl;
    }

    cout << "Deleting: " << StudentRepository::remove(101) << endl;

    cout << "Finding after deletion: " << StudentRepository::findByRoll(101, result) << endl;

    return 0;
}