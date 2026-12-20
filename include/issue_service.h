#ifndef ISSUE_SERVICE_H
#define ISSUE_SERVICE_H

#include "issue.h"
#include <vector>

class IssueService
{
public:
    static std::vector<Issue> getAllIssues();

    static bool findIssue(int issueId, Issue &result);

    static bool addIssue(const Issue &issue);

    static bool updateIssue(int issueId, const Issue &updatedIssue);

    static bool deleteIssue(int issueId);

    static bool isBookIssued(int bookId);

    static int getReturnStatus(int issueId);

    static bool hasAvailableBook();
};

#endif