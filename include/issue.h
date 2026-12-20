#ifndef ISSUE_H
#define ISSUE_H

#include "student.h"
#include "books.h"
#include <cstddef>

class Issue
{
    int issue_id, student_id, book_id, days;
    char date[30], date2[30], date3[30];

public:
    Issue();
    Issue(int ii, int si, int bi, char d[], int da, char rda[], char dda[]);

    static void header();
    void display() const;

    int getIssueId() const
    {
        return issue_id;
    }

    int getStudentId() const
    {
        return student_id;
    }

    int getBookId() const
    {
        return book_id;
    }

    int getDays() const
    {
        return days;
    }

    const char *getIssueDate() const
    {
        return date;
    }

    const char *getReturnDate() const
    {
        return date2;
    }

    const char *getDuedate() const
    {
        return date3;
    }

    friend void display(int t3);
    friend int search(int target);
    friend void dlt(int trgt);
    friend void update(int t1);
    friend void insert(int t2);
    friend void update_book(int t4);
    friend int issued_book(int id);
    friend void displayIssuedBooks();
    friend void displayReturnedBooks();
    friend int returned_book(int issueid);
};

int available_book();
int issued_book(int id);
int num(const char *msg = "", int menu = 0, char *date = NULL);

int compareDate(char d1[], char d2[]);
int validBookUpdate(int currentBook);
int returned_book(int issueid);
int validDays();
int validStudent();
int validBook();

void calculateDueDate(char issue[], int days, char due[]);
int fine(char due[], char ret[]);

void display(int t3);
int search(int target);
void dlt(int trgt);
void update(int t1);
void update_book(int t4);
void insert(int t2);

void delay(int ms);
void loading();
void clear();
void pause();

void displayAllIssue();
void displayIssuedBooks();
void displayReturnedBooks();

void issue_menu();

#endif