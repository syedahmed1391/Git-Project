#include <iostream>
#include "repository.h"
#include "utilities.h"

int main()
{
    Repository repo;

    print ( "===== Mini Git Initialization Test =====\n\n" );

    bool result = initializeRepository(repo);

    if (result)
    {
        print ( "\nTest passed: Project folder is valid and ready!\n" );
    }
    else
    {
        print ( "\nTest result: Initialization validation failed.\n" );
    }

    return 0;
}
