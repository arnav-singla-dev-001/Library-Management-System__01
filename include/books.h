#ifndef BOOKS_H
#define BOOKS_H

class Book
{
    int id, price;
    char name[20], author[30];

public:
    Book();
    Book(int r, char n[], char a[], int p);
    
    static void header();
    void display();
    int getId() const
    {
        return id;
    }

    friend void display_b(int t3);
    friend int search_b(int target);
    friend void dlt_b(int trgt);
    friend void update_b(int t1);
    friend void insert_b(int t2);
    friend int available_book();
};

void displayAllBooks();
void display_b(int t3);
int search_b(int target);
void dlt_b(int trgt);
void update_b(int t1);
void insert_b(int t2);

int num_b(const char *msg = "", int menu = 0);

void delay_b(int ms);
void loading_b();
void clear_b();
void pause_b();

void book_menu();

#endif