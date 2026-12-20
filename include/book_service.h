#ifndef BOOK_SERVICE_H
#define BOOK_SERVICE_H

#include "books.h"
#include <vector>

class BookService
{
public:
    static std::vector<Book> getAllBooks();

    static bool findBook(int id, Book &result);

    static bool addBook(const Book &book);

    static bool updateBook(int id, const Book &updatedBook);

    static bool deleteBook(int id);
};

#endif