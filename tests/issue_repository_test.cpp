#include "../include/issue_repository.h"
#include <iostream>
#include <cstdio>

using namespace std;

int main()
{
    remove("Issue.dat");

    Issue issue1(1, 101, 201, (char *)"20/12/2026", 7,
                 (char *)"-----", (char *)"27/12/2026");

    cout << "Adding: "
         << IssueRepository::add(issue1) << endl;

    Issue found;

    cout << "Finding: "
         << IssueRepository::findById(1, found) << endl;

    cout << "Book issued: "
         << IssueRepository::isBookIssued(201) << endl;

    cout << "Return status: "
         << IssueRepository::getReturnStatus(1) << endl;

    Issue updated(1, 101, 201, (char *)"20/12/2026", 7,
                  (char *)"25/12/2026", (char *)"27/12/2026");

    cout << "Updating: "
         << IssueRepository::update(1, updated) << endl;

    cout << "Return status after update: "
         << IssueRepository::getReturnStatus(1) << endl;

    cout << "Total issues: "
         << IssueRepository::getAll().size() << endl;

    cout << "Deleting: "
         << IssueRepository::remove(1) << endl;

    cout << "Finding after deletion: "
         << IssueRepository::findById(1, found) << endl;

    remove("Issue.dat");

    return 0;
}