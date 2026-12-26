#include "utilities.h"
#include "repository.h"

#include <iostream>
#include <new>
#include <cerrno>
#include <sys/stat.h>

void print ( std::string context ) {
    std::cout << context;
}

// Checks whether an existing Mini Git repository has the required structure
bool validateRepository ( const std::string& path ) {

    // 1. Check whether the repository path exists
    struct stat pathInfo;

    if ( stat ( path.c_str( ) , &pathInfo ) != 0 ) {
        print ( "Error: Unable to inspect repository directory.\n" );
        return false;
    }

    // 2. Check whether the repository path is a directory
    if ( !S_ISDIR ( pathInfo.st_mode ) ) {
        print ( "Error: .minigit exists but is not a directory.\n" );
        return false;
    }

    // 3. Check required metadata files
    std::string headPath = path + "/HEAD.txt";
    std::string branchesPath = path + "/branches.txt";
    std::string commitsFilePath = path + "/commits.txt";

    struct stat fileInfo;

    if ( stat ( headPath.c_str( ) , &fileInfo ) != 0 || !S_ISREG( fileInfo.st_mode ) ) {
        print ( "Error: HEAD.txt is missing or is not a regular file.\n" );
        return false;
    }

    if ( stat ( branchesPath.c_str( ) , &fileInfo ) != 0 || !S_ISREG( fileInfo.st_mode ) ) {
        print ( "Error: branches.txt is missing or is not a regular file.\n" );
        return false;
    }

    if ( stat ( commitsFilePath.c_str( ) , &fileInfo ) != 0 || !S_ISREG( fileInfo.st_mode ) ) {
        print ( "Error: commits.txt is missing or is not a regular file.\n" );
        return false;
    }

    // 4. Check required directories
    std::string stagingPath = path + "/staging";
    std::string commitsPath = path + "/commits";

    struct stat directoryInfo;

    if ( stat ( stagingPath.c_str( ) , &directoryInfo ) != 0 || !S_ISDIR( directoryInfo.st_mode ) ) {
        print ( "Error: staging directory is missing or invalid.\n" );
        return false;
    }

    if ( stat ( commitsPath.c_str( ) , &directoryInfo ) != 0 || !S_ISDIR( directoryInfo.st_mode ) ) {
        print ( "Error: commits directory is missing or invalid.\n" );
        return false;
    }

    return true;
}

bool initializeRepositoryData ( Repository& repo ) {

    // main branch is set to main
    repo.currentBranch = "main";

    try {
       // branch array
       repo.branches = new Branch[1];
    }
    catch( const std::bad_alloc& ) {
        print ( "Error: Unable to allocate memory for branches.\n" );
        return false;
    }

    // updating the counts of branches
    repo.branches_count = 1;
    repo.branches_capacity = 1;

    // initialize the  first element of branchName and commitID
    repo.branches[0].branchName = "main";
    repo.branches[0].latestCommitID = 0;

    return true;
}

bool initializeRepository ( Repository& repo ) {
    
    // Ask the user for the project folder path
    print ( "Enter the project folder path: " );
    std::getline ( std::cin , repo.repositoryPath );

    // Check for empty input
    if ( repo.repositoryPath.empty( ) ) {
        print ( "Error: Path cannot be empty.\n" );
        return false;
    }

    // Validate the project folder
    struct stat pathInfo;

    if ( stat ( repo.repositoryPath.c_str( ) , &pathInfo ) != 0 ) {
        print ( "Error: Folder does not exist or cannot be accessed.\n" );
        return false;
    }

    // Check whether the path is a directory
    if ( !S_ISDIR ( pathInfo.st_mode ) ) {
        print ( "Error: The given path is not a directory.\n" );
        return false;
    }

    // Construct the .minigit path dynamically
    std::string miniGitPath = repo.repositoryPath;

    if ( miniGitPath.back( ) != '/' && miniGitPath.back( ) != '\\' ) {
        miniGitPath += '/';
    }

    miniGitPath += ".minigit";

    // Check whether .minigit already exists
    struct stat miniGitInfo;

    if ( stat ( miniGitPath.c_str( ) , &miniGitInfo ) == 0 ) {
        if ( validateRepository ( miniGitPath ) ) {
            print ( "A valid Mini Git repository already exists.\n" );
        }
        else {
            print ( "The existing Mini Git repository is incomplete or damaged.\n" );
        }
        return false;
    }
    else if ( errno != ENOENT ) {
        print ( "Error: Unable to inspect the .minigit path.\n" );
        return false;
    }

    // Create the .minigit directory
    if ( !createDirectory( miniGitPath ) ) {
        return false;
    }


    std::string stagingPath = miniGitPath + "/staging";
    std::string commitsPath = miniGitPath + "/commits";

    if ( !createDirectory( stagingPath ) ) {
        print ( "Error: Failed to create staging directory.\n" );
        return false;
    }

    if ( !createDirectory( commitsPath ) ) {
        print ( "Error: Failed to create commits directory.\n" );
        return false;
    }


    // Create initial repository metadata files
    std::string headPath = miniGitPath + "/HEAD.txt";
    std::string branchesPath = miniGitPath + "/branches.txt";
    std::string commitsFilePath = miniGitPath + "/commits.txt";


    if ( !createFile ( headPath , "main" ) ) {
        return false;
    }

    if ( !createFile ( branchesPath , "main 0" ) ) {
        return false;
    }

    if ( !createFile ( commitsFilePath , "" ) ) {
        return false;
    }

    if ( !initializeRepositoryData ( repo ) ) {
    return false;
    }

    print ( "\nMini Git repository directory created successfully!\n" );
    return true;
}
