#include "../include/book_service.h"
#include "../include/book_repository.h"
#include "../include/issue_repository.h"

using namespace std;

vector<Book> BookService::getAllBooks()
{
    return BookRepository::getAll();
}

bool BookService::findBook(int id, Book &result)
{
    if (id <= 0)
        return false;

    return BookRepository::findById(id, result);
}

bool BookService::addBook(const Book &book)
{
    if (book.getId() <= 0)
        return false;

    return BookRepository::add(book);
}

bool BookService::updateBook(int id, const Book &updatedBook)
{
    if (id <= 0 || updatedBook.getId() != id)
        return false;

    return BookRepository::update(id, updatedBook);
}

bool BookService::deleteBook(int id)
{
    if (id <= 0)
        return false;

    if (IssueRepository::isBookIssued(id))
        return false;

    return BookRepository::remove(id);
}