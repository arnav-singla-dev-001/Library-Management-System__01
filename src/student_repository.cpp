#include "../include/student_repository.h"

#include <fstream>
#include <cstdio>

using namespace std;
static bool replaceStudentFile()
{
    if (std::rename("Student.dat", "Student_backup.dat") != 0)
        return false;

    if (std::rename("Student_temp.dat", "Student.dat") != 0)
    {
        std::rename("Student_backup.dat", "Student.dat");
        return false;
    }

    std::remove("Student_backup.dat");

    return true;
}

vector<Student> StudentRepository::getAll()
{
    vector<Student> students;
    Student s;

    ifstream fin("Student.dat", ios::binary);

    if (!fin)
        return students;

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

    for (const Student &s : students)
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

    fout.write(reinterpret_cast<const char *>(&student), sizeof(Student));

    bool success = fout.good();
    fout.close();

    return success;
}

bool StudentRepository::update(int roll, const Student &updatedStudent)
{
    if (updatedStudent.getRoll() != roll)
        return false;

    ifstream fin("Student.dat", ios::binary);

    if (!fin)
        return false;

    ofstream fout("Student_temp.dat", ios::binary);

    if (!fout)
    {
        fin.close();
        return false;
    }

    Student s;
    bool found = false;

    while (fin.read(reinterpret_cast<char *>(&s), sizeof(Student)))
    {
        if (s.getRoll() == roll)
        {
            fout.write(reinterpret_cast<const char *>(&updatedStudent), sizeof(Student));
            found = true;
        }
        else
        {
            fout.write(reinterpret_cast<const char *>(&s), sizeof(Student));
        }
    }

    bool success = fin.eof() && found && fout.good();

    fin.close();
    fout.close();

    if (!success)
    {
        std::remove("Student_temp.dat");
        return false;
    }

    return replaceStudentFile();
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

    return replaceStudentFile();
}
