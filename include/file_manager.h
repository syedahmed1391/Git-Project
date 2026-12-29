#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "repository.h"
#include <string>

//  Checks whether an existing Mini Git file has the required structure
bool validateFile ( const std::string& filePath );
// Adds a file to the repository's tracked-file list
bool addFile ( Repository& repo , const std::string& filename );

#endif
