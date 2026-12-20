#include "../include/issue_service.h"
#include "../include/issue_repository.h"
#include "../include/book_repository.h"
#include "../include/student_repository.h"
#include <cstring>

using namespace std;

vector<Issue> IssueService::getAllIssues()
{
    return IssueRepository::getAll();
}

bool IssueService::findIssue(int issueId, Issue &result)
{
    if (issueId <= 0)
        return false;

    return IssueRepository::findById(issueId, result);
}

bool IssueService::addIssue(const Issue &issue)
{
    Book book;
    Student student;

    if (issue.getIssueId() <= 0 ||
        issue.getBookId() <= 0 ||
        issue.getStudentId() <= 0 ||
        issue.getDays() <= 0)
        return false;

    if (!BookRepository::findById(issue.getBookId(), book))
        return false;

    if (!StudentRepository::findByRoll(issue.getStudentId(), student))
        return false;

    if (IssueRepository::isBookIssued(issue.getBookId()))
        return false;

    return IssueRepository::add(issue);
}

bool IssueService::updateIssue(int issueId, const Issue &updatedIssue)
{
    Issue current;
    Book book;
    Student student;

    if (issueId <= 0 ||
        updatedIssue.getIssueId() != issueId ||
        updatedIssue.getBookId() <= 0 ||
        updatedIssue.getStudentId() <= 0 ||
        updatedIssue.getDays() <= 0)
        return false;

    if (!IssueRepository::findById(issueId, current))
        return false;

    if (updatedIssue.getStudentId() != current.getStudentId())
        return false;

    if (updatedIssue.getBookId() != current.getBookId())
        return false;

    if (!BookRepository::findById(updatedIssue.getBookId(), book))
        return false;

    if (!StudentRepository::findByRoll(updatedIssue.getStudentId(), student))
        return false;

    return IssueRepository::update(issueId, updatedIssue);
}

bool IssueService::deleteIssue(int issueId)
{
    if (issueId <= 0)
        return false;

    return IssueRepository::remove(issueId);
}

bool IssueService::isBookIssued(int bookId)
{
    if (bookId <= 0)
        return false;

    return IssueRepository::isBookIssued(bookId);
}

int IssueService::getReturnStatus(int issueId)
{
    if (issueId <= 0)
        return -1;

    return IssueRepository::getReturnStatus(issueId);
}

bool IssueService::hasAvailableBook()
{
    vector<Book> books = BookRepository::getAll();
    vector<Issue> issues = IssueRepository::getAll();

    for (const Book &book : books)
    {
        bool issued = false;

        for (const Issue &issue : issues)
        {
            if (issue.getBookId() == book.getId() &&
                strcmp(issue.getReturnDate(), "-----") == 0)
            {
                issued = true;
                break;
            }
        }

        if (!issued)
            return true;
    }

    return false;
}