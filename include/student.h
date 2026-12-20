#ifndef STUDENT_H
#define STUDENT_H

class Student
{
    int roll;
    char name[20], cls[30];

public:
    Student();
    Student(int r, char n[], char c[]);

    static void header();
    void display();

    int getRoll() const
    {
        return roll;
    }

    friend void display_s(int t3);
    friend int search_s(int target);
    friend void dlt_s(int trgt);
    friend void update_s(int t1);
    friend void insert_s(int t2);
};

void displayAll();
void display_s(int t3);
int search_s(int target);
void dlt_s(int trgt);
void update_s(int t1);
void insert_s(int t2);

int num_s(const char *msg = "", int menu = 0);

void delay_s(int ms);
void loading_s();
void clear_s();
void pause_s();

void student_menu();

#endif