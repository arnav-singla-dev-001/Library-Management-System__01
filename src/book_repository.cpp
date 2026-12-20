#include "../include/book_repository.h"

#include <fstream>
#include <vector>

using namespace std;

vector<Book> BookRepository::getAll()
{
    vector<Book> books;
    Book b;

    ifstream fin("Book.dat", ios::binary);

    while (fin.read((char *)&b, sizeof(b)))
    {
        books.push_back(b);
    }

    fin.close();

    return books;
}

bool BookRepository::findById(int id, Book &result)
{
    vector<Book> books = getAll();

    for (Book b : books)
    {
        if (b.getId() == id)
        {
            result = b;
            return true;
        }
    }

    return false;
}

bool BookRepository::add(const Book &book)
{
    Book existing;

    if (findById(book.getId(), existing))
    {
        return false;
    }

    ofstream fout("Book.dat", ios::binary | ios::app);

    if (!fout)
    {
        return false;
    }

    fout.write((char *)&book, sizeof(Book));

    return fout.good();
}

bool BookRepository::update(int id, const Book &updatedBook)
{
    if (updatedBook.getId() != id)
    {
        return false;
    }

    fstream file("Book.dat", ios::binary | ios::in | ios::out);

    if (!file)
    {
        return false;
    }

    Book b;

    while (file.read((char *)&b, sizeof(b)))
    {
        if (b.getId() == id)
        {
            file.seekp(-static_cast<streamoff>(sizeof(Book)), ios::cur);
            file.write((char *)&updatedBook, sizeof(Book));

            bool success = file.good();
            file.close();

            return success;
        }
    }

    file.close();
    return false;
}

bool BookRepository::remove(int id)
{
    ifstream fin("Book.dat", ios::binary);
    ofstream fout("Book_temp.dat", ios::binary);

    if (!fin || !fout)
    {
        fin.close();
        fout.close();
        std::remove("Book_temp.dat");
        return false;
    }

    Book b;
    bool found = false;

    while (fin.read((char *)&b, sizeof(b)))
    {
        if (b.getId() == id)
        {
            found = true;
            continue;
        }

        fout.write((char *)&b, sizeof(b));
    }

    bool success = fin.eof() && fout.good();

    fin.close();
    fout.close();

    if (!success || !found)
    {
        std::remove("Book_temp.dat");
        return false;
    }

    if (std::remove("Book.dat") != 0)
    {
        std::remove("Book_temp.dat");
        return false;
    }

    if (std::rename("Book_temp.dat", "Book.dat") != 0)
    {
        return false;
    }

    return true;
}