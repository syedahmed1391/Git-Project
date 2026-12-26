#include "utilities.h"

#include <iostream>
#include <fstream>
#include <cerrno>
#include <direct.h>
#include <sys/stat.h>

void print ( std::string context ) {
    std::cout << context;
}

bool createDirectory ( const std::string& path ) {
    
    // 1.checking whether the path is empty
    if ( path.empty( ) ) {
        print ( "Error: Directory path cannot be empty.\n" );
        return false;
    }

    // 2.checking whether the path already exists
    struct stat pathInfo;

    if ( stat( path.c_str( ), &pathInfo ) == 0 )
    {
        //verifying that the existing path is a directory
        if ( S_ISDIR( pathInfo.st_mode ) ) {
            return true;
        }

        print ( "Error: A file already exists at this path.\n" );
        return false;
    }
    else if ( errno != ENOENT ) {
        print ( "Error: Unable to inspect directory path.\n" );
        return false;
    }

    // 3.creating the directory
    if ( _mkdir( path.c_str( ) ) != 0 ) {
        print ( "Error: Failed to create directory.\n" );
        return false;
    }

    return true;
}

bool createFile ( const std::string& path , const std::string& content ) {
    
    // 1.checking path is empty
    if ( path.empty( ) ) {
        print ( "Error: Path can't be empty\n" );
        return false;
    }

    // 2.checking whether the path already exists
    struct stat pathInfo;

    if ( stat( path.c_str( ) , &pathInfo ) == 0 ) {
        print ( "Error: A file or directory already exists at this path.\n" );
        return false;
    }
    else if ( errno != ENOENT ) {
        print ( "Error: Unable to inspect file path.\n" );
        return false;
    }

    // 3.creating the file
    std::ofstream newFile ( path );

    if ( !newFile.is_open( ) ) {
        print ( "Error: Failed to create file.\n" );
        return false;
    }

    // 4.writing inital content
    newFile << content;

    if ( !newFile.good( ) ) {
        print ( "Error: Failed to write content to file.\n" );
        newFile.close();
        return false;
    }

    // 5.closing the file
    newFile.close();
    
    if ( newFile.fail( ) ) {
        print ( "Error: Failed to close file properly.\n" );
        return false;
    }

    return true;
}
