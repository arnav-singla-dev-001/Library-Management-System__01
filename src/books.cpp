#include "../include/books.h"
#include "../include/book_service.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <limits>
#include <ctime>
#include <cstdlib>
#include <cstdio>

using namespace std;
Book::Book()
{
    id = 0;
    strcpy(name, "");
    strcpy(author, "");
    price = 0;
}
Book::Book(int r, char n[], char a[], int p)
{
    id = r;
    strcpy(name, n);
    strcpy(author, a);
    price = p;
}

void Book::header()
{
    cout << "\n"
         << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(30) << "Author"
         << setw(10) << "Price" << endl;
    cout << setfill('-') << setw(70) << "-" << setfill(' ') << endl;
}

void Book::display()
{
    cout << setw(10) << id
         << setw(20) << name
         << setw(30) << author
         << setw(10) << price << endl;
}

void displayAllBooks()
{
    vector<Book> books = BookService::getAllBooks();

    if (books.empty())
    {
        cout << "\nNo book records found.\n";
        return;
    }

    Book::header();

    for (Book b : books)
    {
        b.display();
    }
}

void display_b(int t3)
{
    Book b;

    if (BookService::findBook(t3, b))
    {
        cout << "\nRecord Found\n\n";
        Book::header();
        b.display();
    }
    else
    {
        cout << "NO RECORD FOUND !!!";
    }
}

int search_b(int target)
{
    Book b;

    return BookService::findBook(target, b) ? 1 : 0;
}

void dlt_b(int trgt)
{
    if (BookService::deleteBook(trgt))
    {
        cout << "\nRecord deleted successfully!\n";
        displayAllBooks();
    }
    else
    {
        cout << "\nERROR: Book not found or could not be deleted.\n";
    }
}

void update_b(int t1)
{
    Book existing;

    if (!BookService::findBook(t1, existing))
    {
        cout << "\nERROR: Book not found!\n";
        return;
    }

    char nname[20], aname[30];
    int pri;

    cout << "Enter New Name : ";
    cin.width(sizeof(nname));
    cin >> nname;

    cout << "Enter Author : ";
    cin.width(sizeof(aname));
    cin >> aname;

    cout << "Enter Price : ";
    cin >> pri;

    Book updatedBook(t1, nname, aname, pri);

    if (BookService::updateBook(t1, updatedBook))
    {
        cout << "\nRecord Updated Successfully.\n\n";
        displayAllBooks();
    }
    else
    {
        cout << "\nERROR: Could not update book.\n";
    }
}

void insert_b(int t2)
{
    char n[20], c[30];
    int p;

    cout << "\nINSERT NEW RECORD\n";

    cout << "Enter Book Name: ";
    cin.width(sizeof(n));
    cin >> n;

    cout << "Enter Author Name: ";
    cin.width(sizeof(c));
    cin >> c;

    cout << "Enter Price: ";
    cin >> p;

    Book newBook(t2, n, c, p);

    if (BookService::addBook(newBook))
    {
        cout << "\nRecord inserted successfully!\n";
        displayAllBooks();
    }
    else
    {
        cout << "\nERROR: Book could not be inserted.\n";
    }
}

int num_b(const char *msg, int menu)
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
            cout << "ERROR : Enter an integer between 1 to 5 !!";
        }
    }
    return roll;
}

void delay_b(int ms)
{
    clock_t start = clock();

    while ((clock() - start) * 1000 / CLOCKS_PER_SEC < ms)
        ;
}

void loading_b()
{
    char spin[] = {'|', '/', '-', '\\'};

    cout << "\nLoading ";

    for (int i = 0; i < 20; i++)
    {
        cout << spin[i % 4];
        cout.flush();
        delay_b(100);
        cout << '\b';
    }
}

void clear_b()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause_b()
{
#ifdef _WIN32
    system("pause");
#else
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
#endif
}

void book_menu()
{
    int choice;
    int id;

    do
    {
        cout << "\n-----MENU-----";
        cout << "\n1. View All Records";
        cout << "\n2. Search Book";
        cout << "\n3. Delete Book";
        cout << "\n4. Update Book";
        cout << "\n5. Insert Book";
        cout << "\n6. Return to Main Menu";
        choice = num_b("\n\nEnter your choice: ", 1);

        switch (choice)
        {
        case 1:

            displayAllBooks();

            break;

        case 2:

            id = num_b("\nEnter Book ID to Search: ");
            display_b(id);
            break;

        case 3:

            id = num_b("\nEnter Book ID to Delete: ");
            dlt_b(id);
            break;

        case 4:

            id = num_b("\nEnter Book ID to Update: ");
            update_b(id);
            break;

        case 5:

            id = num_b("Enter new Book ID to insert: ");

            if(search_b(id))
            {
                cout << "\nERROR: Book ID already exists.\n";
                break;
            }

            insert_b(id);
            break;

        case 6:
            cout << "Returning.....\n";
            break;

        default:
            cout << "\nInvalid!";
        }
        if (choice != 6)
        {
            pause_b();
            loading_b();
            clear_b();
        }
    } while (choice != 6);
}