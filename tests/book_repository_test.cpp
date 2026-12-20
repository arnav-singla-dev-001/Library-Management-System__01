#include "../include/book_repository.h"
#include <iostream>

using namespace std;

int main()
{
    char name[] = "TestBook";
    char author[] = "TestAuthor";

    Book b1(101, name, author, 500);

    cout << "Adding: " << BookRepository::add(b1) << endl;

    Book result;

    cout << "Finding: " << BookRepository::findById(101, result) << endl;

    cout << "Total books: " << BookRepository::getAll().size() << endl;

    char newName[] = "UpdatedBook";
char newAuthor[] = "UpdatedAuthor";

Book updatedBook(101, newName, newAuthor, 750);

cout << "Updating: " << BookRepository::update(101, updatedBook) << endl;

Book updatedResult;

if (BookRepository::findById(101, updatedResult))
{
    cout << "Updated record found successfully." << endl;
}

    cout << "Deleting: " << BookRepository::remove(101) << endl;

    cout << "Finding after deletion: " << BookRepository::findById(101, result) << endl;

    return 0;
}