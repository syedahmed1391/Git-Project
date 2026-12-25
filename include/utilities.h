#ifndef UTILITIES_H
#define UTILITIES_H

#include <string>

bool createDirectory ( const std::string& path );
bool createFile ( const std::string& path , const std::string& content );

#endif