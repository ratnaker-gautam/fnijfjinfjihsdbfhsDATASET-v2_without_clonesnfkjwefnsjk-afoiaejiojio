//Falcon2-11B DATASET v1.0 Category: Disk space analyzer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <errno.h>
#include <sys/stat.h>

// Function to recursively traverse directories and get the total size of all files and subdirectories
size_t get_total_size(const char* path, size_t size) {
    struct stat st;
    DIR* dir;
    struct dirent* ent;

    // Check if the path exists
    if (stat(path, &st) == 0) {
        // If it is a directory, traverse it recursively
        if (S_ISDIR(st.st_mode)) {
            dir = opendir(path);
            if (dir!= NULL) {
                while ((ent = readdir(dir))!= NULL) {
                    size += get_total_size(path, size);
                }
                closedir(dir);
            }
        }
        // If it is a regular file, add its size to the total
        else if (S_ISREG(st.st_mode)) {
            size += st.st_size;
        }
    }

    return size;
}

int main() {
    // Get the total size of the current directory
    size_t totalSize = get_total_size("/", 0);

    // Convert the size to a human-readable format
    char* sizeStr = malloc(sizeof(char) * 20);
    snprintf(sizeStr, sizeof(sizeStr), "%lu", totalSize);

    // Print the total size
    printf("Total size of current directory: %s\n", sizeStr);

    // Free the memory allocated for the size string
    free(sizeStr);

    return 0;
}