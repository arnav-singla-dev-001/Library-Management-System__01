#include "../include/issue_repository.h"
#include <fstream>
#include <cstdio>
#include <cstring>

using namespace std;

static bool replaceIssueFile()
{
    if (std::rename("Issue.dat", "Issue_backup.dat") != 0)
        return false;

    if (std::rename("Issue_temp.dat", "Issue.dat") != 0)
    {
        std::rename("Issue_backup.dat", "Issue.dat");
        return false;
    }

    std::remove("Issue_backup.dat");

    return true;
}

vector<Issue> IssueRepository::getAll()
{
    vector<Issue> issues;
    Issue temp;

    ifstream fin("Issue.dat", ios::binary);

    if (!fin)
        return issues;

    while (fin.read(reinterpret_cast<char *>(&temp), sizeof(Issue)))
    {
        issues.push_back(temp);
    }

    fin.close();
    return issues;
}

bool IssueRepository::findById(int issueId, Issue &result)
{
    vector<Issue> issues = getAll();

    for (const Issue &issue : issues)
    {
        if (issue.getIssueId() == issueId)
        {
            result = issue;
            return true;
        }
    }

    return false;
}

bool IssueRepository::add(const Issue &issue)
{
    Issue temp;

    if (findById(issue.getIssueId(), temp))
        return false;

    ofstream fout("Issue.dat", ios::binary | ios::app);

    if (!fout)
        return false;

    fout.write(reinterpret_cast<const char *>(&issue), sizeof(Issue));

    bool success = fout.good();
    fout.close();

    return success;
}

bool IssueRepository::update(int issueId, const Issue &updatedIssue)
{
    ifstream fin("Issue.dat", ios::binary);

    if (!fin)
        return false;

    ofstream fout("Issue_temp.dat", ios::binary);

    if (!fout)
    {
        fin.close();
        return false;
    }

    Issue temp;
    bool found = false;

    while (fin.read(reinterpret_cast<char *>(&temp), sizeof(Issue)))
    {
        if (temp.getIssueId() == issueId)
        {
            fout.write(reinterpret_cast<const char *>(&updatedIssue), sizeof(Issue));
            found = true;
        }
        else
        {
            fout.write(reinterpret_cast<const char *>(&temp), sizeof(Issue));
        }
    }

    bool success = fin.eof() && found && fout.good();

    fin.close();
    fout.close();

    if (!success)
    {
        std::remove("Issue_temp.dat");
        return false;
    }

    return replaceIssueFile();
}

bool IssueRepository::remove(int issueId)
{
    ifstream fin("Issue.dat", ios::binary);

    if (!fin)
        return false;

    ofstream fout("Issue_temp.dat", ios::binary);

    if (!fout)
    {
        fin.close();
        return false;
    }

    Issue temp;
    bool found = false;

    while (fin.read(reinterpret_cast<char *>(&temp), sizeof(Issue)))
    {
        if (temp.getIssueId() == issueId)
        {
            found = true;
        }
        else
        {
            fout.write(reinterpret_cast<const char *>(&temp), sizeof(Issue));
        }
    }

    bool success = fin.eof() && found && fout.good();

    fin.close();
    fout.close();

    if (!success)
    {
        std::remove("Issue_temp.dat");
        return false;
    }

    return replaceIssueFile();
}

bool IssueRepository::isBookIssued(int bookId)
{
    vector<Issue> issues = getAll();

    for (const Issue &issue : issues)
    {
        if (issue.getBookId() == bookId &&
            strcmp(issue.getReturnDate(), "-----") == 0)
        {
            return true;
        }
    }

    return false;
}

int IssueRepository::getReturnStatus(int issueId)
{
    Issue issue;

    if (!findById(issueId, issue))
        return -1;

    if (strcmp(issue.getReturnDate(), "-----") == 0)
        return 0;

    return 1;
}