//Falcon2-11B DATASET v1.0 Category: System administration ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

int main()
{
    // Get the current working directory
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == NULL)
    {
        perror("getcwd()");
        exit(EXIT_FAILURE);
    }

    // Create a directory in the current working directory
    if (mkdir("my_dir", 0755) == -1)
    {
        perror("mkdir()");
        exit(EXIT_FAILURE);
    }

    // Change to the newly created directory
    if (chdir("my_dir") == -1)
    {
        perror("chdir()");
        exit(EXIT_FAILURE);
    }

    // Get the list of files and directories in the current directory
    DIR *dir = opendir(".");
    if (dir == NULL)
    {
        perror("opendir()");
        exit(EXIT_FAILURE);
    }

    struct dirent *ent;
    while ((ent = readdir(dir))!= NULL)
    {
        printf("%s\n", ent->d_name);
    }

    closedir(dir);

    // Remove the directory
    if (rmdir("my_dir") == -1)
    {
        perror("rmdir()");
        exit(EXIT_FAILURE);
    }

    // Change back to the original working directory
    if (chdir(cwd) == -1)
    {
        perror("chdir()");
        exit(EXIT_FAILURE);
    }

    return 0;
}