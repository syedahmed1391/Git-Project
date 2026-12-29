#include "utilities.h"
#include "repository.h"
#include "file_manager.h"

#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <cerrno>
#include <new>

bool validateFile ( const std::string& filePath ) {

    // checking path is empty
    if ( filePath.empty( ) ) {
        print ( "Error: Path cannot be empty.\n" );
        return false;
    }

    // checking whether the file exists
    struct stat pathInfo;

    if ( stat( filePath.c_str( ) , &pathInfo ) != 0 ) {

        // Reject an empty file path
        if ( errno == ENOENT ) {
            print ( "Error: File does not exist.\n" );
        }
        else {
            print ( "Error: Unable to inspect file path.\n" );
        }
        return false;
    }

    // Ensure the path refers to a regular file
    if ( !S_ISREG ( pathInfo.st_mode ) ) {
        print ( "Error: The specified path is not a regular file.\n" );
        return false;
    }

    // Verify that the file can be opened for reading
    std::ifstream file ( filePath );

    if ( !file.is_open( ) ) {
        print ( "Error: Unable to open file for reading.\n" );
        return false;
    }

    file.close();

    return true;
}

bool addFile ( Repository& repo , const std::string& filename ) {

    //reject empty file name
    if ( filename.empty( ) ) {
        print ( "Erro: File-name cannot be empty\n" );
        return false;
    }

    //building the complete file path
    std::string filePath = repo.repositoryPath;

    if ( filePath.empty( ) ) {
        print ( "Error: Repository path is not set.\n" );
        return false;
    }

    if ( filePath.back( ) != '/' && filename.back( ) != '\\' ) {
        filePath += '/';
    }

    filePath += filename;

    // validate the file
    if ( !validateFile ( filePath ) ) {
        return false;
    }

    // Check file is already tracked
    for ( int i = 0; i < repo.files_capacity; i++ ) {
        if ( repo.files[i].filename == filename ) {
            print ( "Error: File is already tracked.\n" );
            return false;
        }
    }

    // Resize dynamic array if it is full
    if ( repo.files_count == repo.files_capacity ) {
        int newCapacity = ( repo.files_capacity == 0 ) ? 2 : repo.files_capacity * 2;
        FileRecord* newFiles = nullptr;
        try {
            newFiles = new FileRecord[ newCapacity ];
        }
        catch ( const std::bad_alloc& ) {
            print ( "Error: Unable to allocate memory for tracked files.\n" );
            return false;
        }

        // Copy existing records into new array
        for ( int i = 0; i < repo.files_capacity; i++ ) {
            newFiles[i] = repo.files[i];
        }

        // Release the old array
        delete[] repo.files;

        // update repository array and capacity
        repo.files = newFiles;
        repo.files_capacity = newCapacity;
    }

    // Add new file record
    repo.files[repo.files_count].filename = filename;
    repo.files[repo.files_count].staged = false;
    repo.files[repo.files_count].modified = false;

    //Update the number of tracked files
    repo.files_count++;

    print ( "Success: File added to tracked files.\n" );

    return true;
}
