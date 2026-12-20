#include "../include/student.h"
#include "../include/student_service.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <limits>
#include <ctime>
#include <cstdlib>
#include <cstdio>

using namespace std;
Student::Student()
{
    roll = 0;
    strcpy(name, "");
    strcpy(cls, "");
}

Student::Student(int r, char n[], char c[])
{
    roll = r;
    strcpy(name, n);
    strcpy(cls, c);
}

void Student::header()
{
    cout << left << setw(20) << "Roll NO"
         << setw(20) << "Name"
         << setw(20) << "Class" << "\n";
}

void Student::display()
{
    cout << left << setw(20) << roll
         << setw(20) << name
         << setw(20) << cls << endl;
}

void displayAll()
{
    vector<Student> students = StudentService::getAllStudents();

    if (students.empty())
    {
        cout << "\nNo student records found.\n";
        return;
    }

    Student::header();

    for (Student s : students)
    {
        s.display();
    }
}

void display_s(int t3)
{
    Student s;

    if (StudentService::findStudent(t3, s))
    {
        cout << "\nRecord Found\n\n";
        Student::header();
        s.display();
    }
    else
    {
        cout << "NO RECORD FOUND !!!";
    }
}

int search_s(int target)
{
    Student s;

    return StudentService::findStudent(target, s) ? 1 : 0;
}

void dlt_s(int trgt)
{
    if (StudentService::deleteStudent(trgt))
    {
        cout << "\nRecord deleted successfully!\n";
        displayAll();
    }
    else
    {
        cout << "\nERROR: Student not found or could not be deleted.\n";
    }
}

void update_s(int t1)
{
    Student existing;

    if (!StudentService::findStudent(t1, existing))
    {
        cout << "\nERROR: Student not found!\n";
        return;
    }

    char nname[20], ncls[30];

    cout << "Enter New Name: ";
    cin.width(sizeof(nname));
    cin >> nname;

    cout << "Enter New Class: ";
    cin.width(sizeof(ncls));
    cin >> ncls;

    Student updatedStudent(t1, nname, ncls);

    if (StudentService::updateStudent(t1, updatedStudent))
    {
        cout << "\nRecord Updated Successfully.\n\n";
        displayAll();
    }
    else
    {
        cout << "\nERROR: Could not update student.\n";
    }
}

void insert_s(int t2)
{
    char n[20], c[30];

    cout << "\nINSERT NEW RECORD\n";

    cout << "Enter Student Name: ";
    cin.width(sizeof(n));
    cin >> n;

    cout << "Enter Class: ";
    cin.width(sizeof(c));
    cin >> c;

    Student newStudent(t2, n, c);

    if (StudentService::addStudent(newStudent))
    {
        cout << "\nRecord inserted successfully!\n";
        displayAll();
    }
    else
    {
        cout << "\nERROR: Student could not be inserted.\n";
    }
}

int num_s(const char *msg, int menu)
{
    int roll;
    char ch;
    while (true)
    {
        try
        {
            cout << msg;
            if (!(cin >> roll))
                throw "Input is not a number.";

            if (cin.get(ch) && ch != '\n')
                throw "Extra characters found.";
            if (menu == 1 && (roll > 6 || roll < 1))
            {
                throw 1.5;
            }
            break;
        }

        catch (const char *e)
        {
            cout << "Error: " << e << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        catch (double e)
        {
            cout << "ERROR : Enter an integer between 1 to 6 !!";
        }
    }
    return roll;
}

void delay_s(int ms)
{
    clock_t start = clock();

    while ((clock() - start) * 1000 / CLOCKS_PER_SEC < ms)
        ;
}

void loading_s()
{
    char spin[] = {'|', '/', '-', '\\'};

    cout << "\nLoading ";

    for (int i = 0; i < 20; i++)
    {
        cout << spin[i % 4];
        cout.flush();
        delay_s(100);
        cout << '\b';
    }
}

void clear_s()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause_s()
{
#ifdef _WIN32
    system("pause");
#else
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
#endif
}

void student_menu()
{
    int choice;
    int roll;

    do
    {
        cout << "\n-----MENU-----";
        cout << "\n1. View All Records";
        cout << "\n2. Search Student";
        cout << "\n3. Delete Student";
        cout << "\n4. Update Student";
        cout << "\n5. Insert Student";
        cout << "\n6. Return to Main Menu";
        choice = num_s("\n\nEnter your choice: ", 1);

        switch (choice)
        {
        case 1:

            displayAll();

            break;

        case 2:

            roll = num_s("\nEnter Roll No to Search: ");
            display_s(roll);
            break;

        case 3:

            roll = num_s("\nEnter Roll No to Delete: ");
            dlt_s(roll);
            break;

        case 4:

            roll = num_s("\nEnter Roll No to Update: ");
            update_s(roll);
            break;

        case 5:
            roll = num_s("Enter new Roll no to insert: ");

            if (search_s(roll))
            {
                cout << "\nERROR: This Roll Number already exists!\n";
                break;
            }

            insert_s(roll);
            break;

        case 6:
            cout << "Returning.....\n";
            break;

        default:
            cout << "\nInvalid!";
        }
        if (choice != 6)
        {
            pause_s();
            loading_s();
            clear_s();
        }
    } while (choice != 6);
}