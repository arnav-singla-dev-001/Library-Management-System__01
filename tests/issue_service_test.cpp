#include "../include/issue_service.h"
#include "../include/book_repository.h"
#include "../include/student_repository.h"
#include <iostream>

using namespace std;

int main()
{
    vector<Book> books = BookRepository::getAll();
    vector<Student> students = StudentRepository::getAll();

    if (books.empty() || students.empty())
    {
        cout << "Required test records not found.\n";
        return 1;
    }

    int bookId = books[0].getId();
    int studentId = students[0].getRoll();
    int issueId = 999999;

    if (IssueService::isBookIssued(bookId))
    {
        cout << "Selected book is already issued. Choose another book.\n";
        return 1;
    }

    Issue invalidDays(issueId, studentId, bookId,
                      (char *)"20/12/2026", 0,
                      (char *)"-----", (char *)"20/12/2026");

    cout << "Invalid days: "
         << IssueService::addIssue(invalidDays) << endl;

    Issue invalidBook(issueId, studentId, -999,
                      (char *)"20/12/2026", 7,
                      (char *)"-----", (char *)"27/12/2026");

    cout << "Invalid book: "
         << IssueService::addIssue(invalidBook) << endl;

    Issue invalidStudent(issueId, -999, bookId,
                         (char *)"20/12/2026", 7,
                         (char *)"-----", (char *)"27/12/2026");

    cout << "Invalid student: "
         << IssueService::addIssue(invalidStudent) << endl;

    Issue validIssue(issueId, studentId, bookId,
                     (char *)"20/12/2026", 7,
                     (char *)"-----", (char *)"27/12/2026");

    cout << "Valid issue: "
         << IssueService::addIssue(validIssue) << endl;

    cout << "Already issued book: "
         << IssueService::isBookIssued(bookId) << endl;

    cout << "Duplicate issue: "
         << IssueService::addIssue(validIssue) << endl;

    Issue returnedIssue(issueId, studentId, bookId,
                        (char *)"20/12/2026", 7,
                        (char *)"25/12/2026", (char *)"27/12/2026");

    cout << "Return update: "
         << IssueService::updateIssue(issueId, returnedIssue) << endl;

    cout << "Book issued after return: "
         << IssueService::isBookIssued(bookId) << endl;

    cout << "Delete issue: "
         << IssueService::deleteIssue(issueId) << endl;

    return 0;
}