#include "../include/book_repository.h"

#include <fstream>
#include <vector>
#include <cstdio>

using namespace std;
static bool replaceBookFile()
{
    if (std::rename("Book.dat", "Book_backup.dat") != 0)
        return false;

    if (std::rename("Book_temp.dat", "Book.dat") != 0)
    {
        std::rename("Book_backup.dat", "Book.dat");
        return false;
    }

    std::remove("Book_backup.dat");

    return true;
}

vector<Book> BookRepository::getAll()
{
    vector<Book> books;
    Book b;

    ifstream fin("Book.dat", ios::binary);

    if (!fin)
        return books;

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

    for (const Book &b : books)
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

    fout.write(reinterpret_cast<const char *>(&book), sizeof(Book));

    bool success = fout.good();
    fout.close();

    return success;
}

bool BookRepository::update(int id, const Book &updatedBook)
{
    if (updatedBook.getId() != id)
        return false;

    ifstream fin("Book.dat", ios::binary);

    if (!fin)
        return false;

    ofstream fout("Book_temp.dat", ios::binary);

    if (!fout)
    {
        fin.close();
        return false;
    }

    Book b;
    bool found = false;

    while (fin.read(reinterpret_cast<char *>(&b), sizeof(Book)))
    {
        if (b.getId() == id)
        {
            fout.write(reinterpret_cast<const char *>(&updatedBook), sizeof(Book));
            found = true;
        }
        else
        {
            fout.write(reinterpret_cast<const char *>(&b), sizeof(Book));
        }
    }

    bool success = fin.eof() && found && fout.good();

    fin.close();
    fout.close();

    if (!success)
    {
        std::remove("Book_temp.dat");
        return false;
    }

    return replaceBookFile();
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

    return replaceBookFile();
}