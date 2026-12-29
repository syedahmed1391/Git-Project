#include <iostream>
#include <string>

#include "repository.h"
#include "file_manager.h"

int main()
{
    Repository repo;

    // Set the test project directory
    repo.repositoryPath = "test_project";

    std::string filename;

    std::cout << "========== Mini Git File Tracking Test ==========\n";

    while (true)
    {
        std::cout << "\nEnter filename to track (or 'exit' to quit): ";
        std::getline(std::cin, filename);

        if (filename == "exit")
        {
            break;
        }

        if (addFile(repo, filename))
        {
            std::cout << "File tracking successful!\n";
        }
        else
        {
            std::cout << "File tracking failed!\n";
        }

        std::cout << "\nTracked files: " << repo.files_count << '\n';
        std::cout << "Array capacity: " << repo.files_capacity << '\n';
    }

    // Display tracked files
    std::cout << "\n========== Tracked Files ==========\n";

    for (int i = 0; i < repo.files_count; i++)
    {
        std::cout << i + 1 << ". "
                  << repo.files[i].filename << '\n';
    }

    // Release dynamically allocated memory
    delete[] repo.files;

    return 0;
}
