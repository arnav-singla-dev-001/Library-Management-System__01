#include "../include/book_service.h"
#include <iostream>

using namespace std;

int main()
{
    char name[] = "ServiceBook";
    char author[] = "TestAuthor";

    Book b1(201, name, author, 500);

    cout << "Adding book: " << BookService::addBook(b1) << endl;

    Book result;

    cout << "Finding book: " << BookService::findBook(201, result) << endl;

    cout << "Total books: " << BookService::getAllBooks().size() << endl;

    char newName[] = "UpdatedBook";
    char newAuthor[] = "NewAuthor";

    Book updatedBook(201, newName, newAuthor, 750);

    cout << "Updating book: " << BookService::updateBook(201, updatedBook) << endl;

    cout << "Deleting book: " << BookService::deleteBook(201) << endl;

    cout << "Finding after deletion: " << BookService::findBook(201, result) << endl;

    cout << "Invalid ID test: " << BookService::addBook(Book(-1, name, author, 100)) << endl;

    return 0;
}