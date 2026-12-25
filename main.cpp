#include <iostream>
#include "repository.h"
#include "utilities.h"

int main()
{
    Repository repo;

    std::cout << "===== Mini Git Initialization Test =====\n\n";

    bool result = initializeRepository(repo);

    if (result)
    {
        std::cout << "\nTest passed: Project folder is valid and ready!\n";
    }
    else
    {
        std::cout << "\nTest result: Initialization validation failed.\n";
    }

    return 0;
}