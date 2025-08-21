//GEMINI-pro DATASET v1.0 Category: System administration ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

int main() {
    // Open the current directory
    DIR *dir = opendir(".");
    if (dir == NULL) {
        perror("opendir");
        return EXIT_FAILURE;
    }

    // Read the directory entries
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        // Check if the entry is a regular file
        struct stat statbuf;
        if (stat(entry->d_name, &statbuf) == -1) {
            perror("stat");
            continue;
        }
        if (!S_ISREG(statbuf.st_mode)) {
            continue;
        }

        // Open the file
        int fd = open(entry->d_name, O_RDONLY);
        if (fd == -1) {
            perror("open");
            continue;
        }

        // Read the file contents
        char buffer[1024];
        ssize_t bytes_read;
        while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
            // Process the file contents
            // ...

            // Write the file contents to stdout
            write(STDOUT_FILENO, buffer, bytes_read);
        }

        // Close the file
        close(fd);
    }

    // Close the directory
    closedir(dir);

    return EXIT_SUCCESS;
}