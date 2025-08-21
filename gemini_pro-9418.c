//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <dirent.h>

int main(int argc, char *argv[]) {
    // Check if the user has provided a valid directory path
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the specified directory
    DIR *dir = opendir(argv[1]);
    if (dir == NULL) {
        perror("Error opening directory");
        return EXIT_FAILURE;
    }

    // Read the directory entries
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        // Check if the entry is a regular file
        struct stat statbuf;
        if (stat(entry->d_name, &statbuf) != 0) {
            perror("Error getting file status");
            continue;
        }
        if (!S_ISREG(statbuf.st_mode)) {
            continue;
        }

        // Get the file size
        off_t size = statbuf.st_size;

        // Get the file owner's username
        char username[1024];
        getlogin_r(username, sizeof(username));

        // Get the file's last modified time
        struct tm *tm = localtime(&statbuf.st_mtime);
        char timebuf[1024];
        strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", tm);

        // Print the file information
        printf("%s %ld %s %s\n", entry->d_name, size, username, timebuf);
    }

    // Close the directory
    closedir(dir);

    return EXIT_SUCCESS;
}