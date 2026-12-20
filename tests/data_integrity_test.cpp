#include "../include/book_service.h"
#include "../include/student_service.h"
#include "../include/issue_service.h"
#include "../include/book_repository.h"
#include "../include/student_repository.h"
#include "../include/issue_repository.h"

#include <iostream>

using namespace std;

int main()
{
    const int bookId = 987654;
    const int studentRoll = 987655;
    const int issueId = 987656;

    char bookName[] = "Test Book";
    char author[] = "Test Author";
    char studentName[] = "Test Student";
    char studentClass[] = "CSE";
    char issueDate[] = "20/12/2026";
    char returnDate[] = "-----";
    char dueDate[] = "27/12/2026";

    Book existingBook;
    Student existingStudent;
    Issue existingIssue;

    if (BookRepository::findById(bookId, existingBook) ||
        StudentRepository::findByRoll(studentRoll, existingStudent) ||
        IssueRepository::findById(issueId, existingIssue))
    {
        cout << "Test IDs already exist. Choose different IDs.\n";
        return 1;
    }

    Book book(bookId, bookName, author, 500);
    Student student(studentRoll, studentName, studentClass);

    cout << "\n--- DATA INTEGRITY TEST ---\n";

    // Test record creation
    bool bookAdded = BookService::addBook(book);
    bool studentAdded = StudentService::addStudent(student);

    cout << "Add test book: "
         << (bookAdded ? "PASS" : "FAIL") << '\n';

    cout << "Add test student: "
         << (studentAdded ? "PASS" : "FAIL") << '\n';

    if (!bookAdded || !studentAdded)
    {
        BookService::deleteBook(bookId);
        StudentService::deleteStudent(studentRoll);
        return 1;
    }

    // Create an active issue
    Issue issue(issueId, studentRoll, bookId,
                issueDate, 7, returnDate, dueDate);

    bool issueAdded = IssueService::addIssue(issue);

    cout << "Create active issue: "
         << (issueAdded ? "PASS" : "FAIL") << '\n';

    if (!issueAdded)
    {
        BookService::deleteBook(bookId);
        StudentService::deleteStudent(studentRoll);
        return 1;
    }

    // Attempt deletion while book is issued
    bool bookDeleted = BookService::deleteBook(bookId);

    cout << "Prevent deletion of issued book: "
         << (!bookDeleted ? "PASS" : "FAIL") << '\n';

    // Attempt deletion while student has an active issue
    bool studentDeleted = StudentService::deleteStudent(studentRoll);

    cout << "Prevent deletion of student with active issue: "
         << (!studentDeleted ? "PASS" : "FAIL") << '\n';

    // Return the book
    char returnedDate[] = "20/12/2026";

    Issue returnedIssue(issueId, studentRoll, bookId,
                        issueDate, 7, returnedDate, dueDate);

    bool returned = IssueService::updateIssue(issueId, returnedIssue);

    cout << "Return test book: "
         << (returned ? "PASS" : "FAIL") << '\n';

    // Delete the issue record
    bool issueDeleted = IssueService::deleteIssue(issueId);

    cout << "Delete test issue: "
         << (issueDeleted ? "PASS" : "FAIL") << '\n';

    // Deletion should now be allowed
    bool bookDeletedAfterReturn = BookService::deleteBook(bookId);
    bool studentDeletedAfterReturn = StudentService::deleteStudent(studentRoll);

    cout << "Delete book after return: "
         << (bookDeletedAfterReturn ? "PASS" : "FAIL") << '\n';

    cout << "Delete student after return: "
         << (studentDeletedAfterReturn ? "PASS" : "FAIL") << '\n';

    cout << "\n--- TEST COMPLETED ---\n";

    return 0;
}