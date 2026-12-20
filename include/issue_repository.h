#ifndef ISSUE_REPOSITORY_H
#define ISSUE_REPOSITORY_H

#include "issue.h"
#include <vector>

class IssueRepository
{
public:
    static std::vector<Issue> getAll();

    static bool findById(int issueId, Issue &result);

    static bool add(const Issue &issue);

    static bool update(int issueId, const Issue &updatedIssue);

    static bool remove(int issueId);

    static bool isBookIssued(int bookId);

    static int getReturnStatus(int issueId);
};

#endif