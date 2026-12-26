#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <string>

// Stores information about a tracked file
struct FileRecord
{
    std::string filename;
    bool staged;
    bool modified;
};

// Stores information about a commit
struct Commit
{
    int commitID;
    int parentCommitID;
    std::string message;
    std::string timestamp;
};

// Stores information about a branch
struct Branch 
{
    std::string branchName;
    int latestCommitID;
};

// Stores the repository's main information and dynamic arrays
struct Repository
{
    std::string repositoryPath;
    std::string currentBranch;

    // Dynamic array of tracked files
    FileRecord* files = nullptr;
    int files_count = 0;
    int files_capacity = 0;

    // Dynamic array of commit
    Commit* commits = nullptr;
    int commits_count = 0;
    int commits_capacity = 0;

    // Dynamic array of branches
    Branch* branches = nullptr;
    int branches_count = 0;
    int branches_capacity = 0;
};

// print function
void print ( std::string context );
// Initializes a new Mini Git repository
bool initializeRepository ( Repository& repo );
// Validate Repository
bool validateRepository ( const std::string& path );
// Initializes repository data
bool initializeRepositoryData ( Repository& repo );

#endif
