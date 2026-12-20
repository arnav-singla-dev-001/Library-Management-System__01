#include "../include/issue.h"
#include "../include/issue_service.h"

#include <iostream>
#include <iomanip>
#include <cstring>
#include <limits>
#include <ctime>
#include <cstdlib>
#include <cstdio>

using namespace std;
Issue::Issue()
{
    issue_id = 0;
    student_id = 0;
    book_id = 0;
    strcpy(date, "");
    days = 0;
    strcpy(date2, "");
    strcpy(date3, "");
}

Issue::Issue(int ii, int si, int bi, char d[], int da, char rda[], char dda[])
{
    issue_id = ii;
    student_id = si;
    book_id = bi;
    strcpy(date, d);
    days = da;
    strcpy(date2, rda);
    strcpy(date3, dda);
}

void Issue::header()
{
    cout << left
         << setw(10) << "Issue ID"
         << setw(15) << "Student ID"
         << setw(15) << "Book ID"
         << setw(20) << "Issue Date"
         << setw(10) << "Days"
         << setw(20) << "Return Date"
         << setw(20) << "Due Date" << endl;
}

void Issue::display() const
{
    cout << left
         << setw(10) << issue_id
         << setw(15) << student_id
         << setw(15) << book_id
         << setw(20) << date
         << setw(10) << days
         << setw(20) << date2
         << setw(20) << date3 << endl;

    if (strcmp(date2, "-----") == 0)
        cout << setw(20) << "Issued";
    else
        cout << setw(20) << "Returned";

    cout << endl;
}

int issued_book(int id)
{
    return IssueService::isBookIssued(id) ? 1 : 0;
}

int available_book()
{
    return IssueService::hasAvailableBook() ? 1 : 0;
}

int num(const char *msg, int menu, char *date)
{
    int x;
    char ch;

    while (true)
    {
        try
        {
            cout << msg;

            // Date Input
            if (menu == 2)
            {
                cin >> date;

                int d, m, y;

                if (sscanf(date, "%d/%d/%d", &d, &m, &y) != 3)
                    throw "ENTER DATE IN dd/mm/yyyy FORMAT";

                tm t = {};
                t.tm_mday = d;
                t.tm_mon = m - 1;
                t.tm_year = y - 1900;
                t.tm_isdst = -1;

                mktime(&t);

                if (t.tm_mday != d || t.tm_mon != m - 1 || t.tm_year != y - 1900)
                    throw "INVALID DATE";

                break;
            }

            // Integer Input
            if (!(cin >> x))
                throw "ENTER VALID INTEGER";

            if (cin.get(ch) && ch != '\n')
                throw "EXTRA CHARACTERS FOUND";

            if (menu == 1 && (x < 1 || x > 9))
                throw 1.5;

            break;
        }

        catch (const char *e)
        {
            cout << "ERROR : " << e << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        catch (double)
        {
            cout << "ERROR : Enter an integer between 1 to 9 !!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    return x;
}

int compareDate(char d1[], char d2[])
{
    int day, month, year;

    tm t1 = {}, t2 = {};

    sscanf(d1, "%d/%d/%d", &day, &month, &year);
    t1.tm_mday = day;
    t1.tm_mon = month - 1;
    t1.tm_year = year - 1900;

    sscanf(d2, "%d/%d/%d", &day, &month, &year);
    t2.tm_mday = day;
    t2.tm_mon = month - 1;
    t2.tm_year = year - 1900;

    time_t time1 = mktime(&t1);
    time_t time2 = mktime(&t2);

    if (time1 < time2)
        return -1;

    if (time1 > time2)
        return 1;

    return 0;
}

int validBookUpdate(int currentBook)
{
    int id;

    while (true)
    {
        id = num("Enter BOOK ID : ");

        if (!search_b(id))
        {
            cout << "ERROR : Invalid BOOK ID!\n";
            continue;
        }

        if (id != currentBook && issued_book(id))
        {
            cout << "ERROR : Book already issued!\n";
            continue;
        }

        return id;
    }
}

int returned_book(int issueid)
{
    return IssueService::getReturnStatus(issueid);
}

int validDays()
{
    int d;

    while (true)
    {
        d = num("Enter ALLOWED DAYS : ");

        if (d > 0)
            return d;

        cout << "ERROR : Days must be greater than zero.\n";
    }
}

int validStudent()
{
    int id;

    while (true)
    {
        id = num("Enter STUDENT ID : ");

        if (search_s(id))
            return id;

        cout << "ERROR : Invalid STUDENT ID!\n";
    }
}

int validBook()
{
    int id;

    while (true)
    {
        id = num("Enter BOOK ID : ");

        if (!search_b(id))
        {
            cout << "ERROR : Invalid BOOK ID!\n";
            continue;
        }

        if (issued_book(id))
        {
            cout << "ERROR : Book already issued!\n";
            continue;
        }

        return id;
    }
}

void calculateDueDate(char issue[], int days, char due[])
{
    int d, m, y;

    sscanf(issue, "%d/%d/%d", &d, &m, &y);

    tm date = {};

    date.tm_mday = d;
    date.tm_mon = m - 1;
    date.tm_year = y - 1900;

    time_t t = mktime(&date);

    t += (long long)days * 24 * 60 * 60;

    tm *newDate = localtime(&t);

    sprintf(due, "%02d/%02d/%04d",
            newDate->tm_mday,
            newDate->tm_mon + 1,
            newDate->tm_year + 1900);
}

int fine(char due[], char ret[])
{
    int d1, m1, y1, d2, m2, y2;

    sscanf(due, "%d/%d/%d", &d1, &m1, &y1);
    sscanf(ret, "%d/%d/%d", &d2, &m2, &y2);

    tm dueDate = {};
    dueDate.tm_mday = d1;
    dueDate.tm_mon = m1 - 1;
    dueDate.tm_year = y1 - 1900;

    tm returnDate = {};
    returnDate.tm_mday = d2;
    returnDate.tm_mon = m2 - 1;
    returnDate.tm_year = y2 - 1900;

    time_t t1 = mktime(&dueDate);
    time_t t2 = mktime(&returnDate);

    int late = (t2 - t1) / (24 * 60 * 60);

    if (late < 0)
        late = 0;

    return late;
}

void display(int t3)
{
    Issue temp;

    if (IssueService::findIssue(t3, temp))
    {
        Issue::header();
        temp.display();
    }
    else
    {
        cout << "\nRecord not found!\n";
    }
}

int search(int target)
{
    Issue temp;

    return IssueService::findIssue(target, temp) ? 1 : 0;
}

void dlt(int trgt)
{
    if (IssueService::deleteIssue(trgt))
    {
        cout << "\nRecord deleted successfully!\n";
        displayAllIssue();
    }
    else
    {
        cout << "\nERROR: Record could not be deleted!\n";
    }
}

void update(int t1)
{
    try
    {
        Issue s1;

        if (!IssueService::findIssue(t1, s1))
            throw "ISSUE ID not found!";

        int currentBook = s1.getBookId();

        int nname = validStudent();
        int bname = validBookUpdate(currentBook);

        char a[30];
        num("Enter ISSUE DATE (dd/mm/yyyy) : ", 2, a);

        int n = validDays();

        char returnDate[30];
        char dueDate[30];

        strcpy(returnDate, "-----");
        calculateDueDate(a, n, dueDate);

        Issue updatedIssue(
            t1,
            nname,
            bname,
            a,
            n,
            returnDate,
            dueDate
        );

        if (!IssueService::updateIssue(t1, updatedIssue))
            throw "Record could not be updated!";

        cout << "\nRecord Updated Successfully.\n";

        Issue::header();

        vector<Issue> issues = IssueService::getAllIssues();

        for (const Issue &issue : issues)
        {
            issue.display();
        }
    }
    catch (const char *e)
    {
        cout << "ERROR : " << e << endl;
    }
}

void update_book(int t4)
{
    try
    {
        Issue s1;

        if (!IssueService::findIssue(t4, s1))
            throw "ISSUE ID not found!";

        if (IssueService::getReturnStatus(t4) == 1)
            throw "Book has already been returned!";

        char rdate[30];

        num("Enter RETURN DATE (dd/mm/yyyy) : ", 2, rdate);

        if (compareDate(rdate, const_cast<char *>(s1.getIssueDate())) == -1)
            throw "Return date cannot be before Issue date!";

        int late = fine(
            const_cast<char *>(s1.getDuedate()),
            rdate
        );

        Issue updatedIssue(
            s1.getIssueId(),
            s1.getStudentId(),
            s1.getBookId(),
            const_cast<char *>(s1.getIssueDate()),
            s1.getDays(),
            rdate,
            const_cast<char *>(s1.getDuedate())
        );

        if (!IssueService::updateIssue(t4, updatedIssue))
            throw "Book return could not be updated!";

        cout << "\nBook Returned Successfully\n\n";

        cout << "Issue Date      : " << s1.getIssueDate() << endl;
        cout << "Due Date        : " << s1.getDuedate() << endl;
        cout << "Return Date     : " << rdate << endl;

        if (late == 0)
        {
            cout << "Status          : Returned On Time" << endl;
        }
        else
        {
            cout << "Late By         : " << late << " day(s)" << endl;
            cout << "Fine            : Rs. " << late * 100 << endl;
        }

        Issue::header();

        vector<Issue> issues = IssueService::getAllIssues();

        for (const Issue &issue : issues)
        {
            issue.display();
        }
    }
    catch (const char *e)
    {
        cout << "ERROR : " << e << endl;
    }
}

void insert(int t2)
{
    try
    {
        if (search(t2))
            throw "ISSUE ID already exists!";

        int s, b, da;
        char d[30], due[30], rda[30] = "-----";

        cout << "\nINSERT NEW RECORD\n";

        s = validStudent();
        b = validBook();

        num("Enter ISSUE DATE (dd/mm/yyyy) : ", 2, d);

        da = validDays();

        calculateDueDate(d, da, due);

        cout << "\nDUE DATE : " << due << endl;

        Issue newIssue(t2, s, b, d, da, rda, due);

        if (!IssueService::addIssue(newIssue))
            throw "Issue record could not be inserted!";

        cout << "\nRecord Inserted Successfully!\n";

        Issue::header();

        vector<Issue> issues = IssueService::getAllIssues();

        for (const Issue &issue : issues)
        {
            issue.display();
        }
    }
    catch (const char *e)
    {
        cout << "ERROR : " << e << endl;
    }
}

void delay(int ms)
{
    clock_t start = clock();

    while ((clock() - start) * 1000 / CLOCKS_PER_SEC < ms)
        ;
}

void loading()
{
    char spin[] = {'|', '/', '-', '\\'};

    cout << "\nLoading ";

    for (int i = 0; i < 20; i++)
    {
        cout << spin[i % 4];
        cout.flush();
        delay(100);
        cout << '\b';
    }
}

void clear()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause()
{
#ifdef _WIN32
    system("pause");
#else
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
#endif
}

void displayAllIssue()
{
    vector<Issue> issues = IssueService::getAllIssues();

    if (issues.empty())
    {
        cout << "\nNo issue records found.\n";
        return;
    }

    Issue::header();

    for (const Issue &issue : issues)
    {
        issue.display();
    }
}

void displayIssuedBooks()
{
    vector<Issue> issues = IssueService::getAllIssues();

    int found = 0;

    cout << "\nCURRENTLY ISSUED BOOKS\n\n";

    for (const Issue &issue : issues)
    {
        if (strcmp(issue.getReturnDate(), "-----") == 0)
        {
            if (found == 0)
                Issue::header();

            found = 1;
            issue.display();
        }
    }

    if (!found)
        cout << "\nNo books are currently issued.\n";
}

void displayReturnedBooks()
{
    vector<Issue> issues = IssueService::getAllIssues();

    int found = 0;

    cout << "\nRETURNED BOOKS\n\n";

    for (const Issue &issue : issues)
    {
        if (strcmp(issue.getReturnDate(), "-----") != 0)
        {
            if (found == 0)
                Issue::header();

            found = 1;
            issue.display();
        }
    }

    if (!found)
        cout << "\nNo returned books found.\n";
}

void issue_menu()
{
    int choice;
    int issue_id;

    do
    {
        cout << "\n-----MENU-----";
        cout << "\n1. View All Records";
        cout << "\n2. Search Issue ID";
        cout << "\n3. Delete Issue ID";
        cout << "\n4. Update Issue Details";
        cout << "\n5. Update Return Date";
        cout << "\n6. Insert New Issue ID";
        cout << "\n7. View All Issued Books";
        cout << "\n8. View All Returned Books";
        cout << "\n9. Return to Main Menu";
        choice = num("\n\nEnter your choice: ", 1);

        switch (choice)
        {
        case 1:

            displayAllIssue();

            break;

        case 2:

            issue_id = num("\nEnter ISSUE ID to Search: ");
            display(issue_id);
            break;

        case 3:

            issue_id = num("\nEnter ISSUE ID to Delete: ");
            dlt(issue_id);
            break;

        case 4:

            issue_id = num("\nEnter ISSUE ID to Update: ");
            update(issue_id);
            break;

        case 5:
            issue_id = num("\nEnter ISSUE ID to add Returning Date: ");
            update_book(issue_id);
            break;

        case 6:

            if (!available_book())
            {
                cout << "\nERROR : No books are available for issue!\n";
                break;
            }

            issue_id = num("Enter new ISSUE ID to insert: ");
            insert(issue_id);
            break;

        case 7:

            displayIssuedBooks();
            break;

        case 8:

            displayReturnedBooks();
            break;

        case 9:
            cout << "Returning.....\n";
            break;

        default:
            cout << "\nInvalid!";
        }
        if (choice != 9)
        {
            pause();
            loading();
            clear();
        }
    } while (choice != 9);
}