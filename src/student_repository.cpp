#include "../include/student_repository.h"

#include <fstream>
#include <cstdio>

using namespace std;

vector<Student> StudentRepository::getAll()
{
    vector<Student> students;
    Student s;

    ifstream fin("Student.dat", ios::binary);

    while (fin.read((char *)&s, sizeof(s)))
    {
        students.push_back(s);
    }

    fin.close();

    return students;
}

bool StudentRepository::findByRoll(int roll, Student &result)
{
    vector<Student> students = getAll();

    for (Student s : students)
    {
        if (s.getRoll() == roll)
        {
            result = s;
            return true;
        }
    }

    return false;
}

bool StudentRepository::add(const Student &student)
{
    Student existing;

    if (findByRoll(student.getRoll(), existing))
    {
        return false;
    }

    ofstream fout("Student.dat", ios::binary | ios::app);

    if (!fout)
    {
        return false;
    }

    fout.write((const char *)&student, sizeof(Student));

    return fout.good();
}

bool StudentRepository::update(int roll, const Student &updatedStudent)
{
    if (updatedStudent.getRoll() != roll)
    {
        return false;
    }

    fstream file("Student.dat", ios::binary | ios::in | ios::out);

    if (!file)
    {
        return false;
    }

    Student s;

    while (file.read((char *)&s, sizeof(s)))
    {
        if (s.getRoll() == roll)
        {
            file.seekp(-static_cast<streamoff>(sizeof(Student)), ios::cur);
            file.write((const char *)&updatedStudent, sizeof(Student));

            bool success = file.good();
            file.close();

            return success;
        }
    }

    file.close();
    return false;
}

bool StudentRepository::remove(int roll)
{
    ifstream fin("Student.dat", ios::binary);
    ofstream fout("Student_temp.dat", ios::binary);

    if (!fin || !fout)
    {
        fin.close();
        fout.close();
        std::remove("Student_temp.dat");
        return false;
    }

    Student s;
    bool found = false;

    while (fin.read((char *)&s, sizeof(s)))
    {
        if (s.getRoll() == roll)
        {
            found = true;
            continue;
        }

        fout.write((const char *)&s, sizeof(Student));
    }

    bool success = fin.eof() && fout.good();

    fin.close();
    fout.close();

    if (!success || !found)
    {
        std::remove("Student_temp.dat");
        return false;
    }

    if (std::remove("Student.dat") != 0)
    {
        std::remove("Student_temp.dat");
        return false;
    }

    if (std::rename("Student_temp.dat", "Student.dat") != 0)
    {
        return false;
    }

    return true;
}
