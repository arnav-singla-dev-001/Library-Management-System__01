#ifndef BOOK_REPOSITORY_H
#define BOOK_REPOSITORY_H

#include "books.h"
#include <vector>

class BookRepository
{
public:
    static std::vector<Book> getAll();
    static bool findById(int id, Book &result);
    static bool add(const Book &book);
    static bool update(int id, const Book &updatedBook);
    static bool remove(int id);
};

#endif