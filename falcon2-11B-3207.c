//Falcon2-11B DATASET v1.0 Category: Disk space analyzer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if a given string is a valid disk path
int isValidPath(char* path) {
    // Check if path ends with "/"
    if (strlen(path) > 1 && path[strlen(path) - 1] == '/')
        return 0;

    // Check if path contains only alphanumeric characters and "-"
    int valid = 1;
    for (int i = 0; i < strlen(path); i++) {
        if (!((path[i] >= '0' && path[i] <= '9') || (path[i] >= 'a' && path[i] <= 'z') || (path[i] >= 'A' && path[i] <= 'Z') || path[i] == '-'))
            valid = 0;
    }

    return valid;
}

// Function to get disk space usage of a given directory
void getDiskUsage(char* dir) {
    FILE* fp = fopen(dir, "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        if (isValidPath(line)) {
            // Process the disk usage of the file/directory
            printf("%s: %ld bytes\n", line, ftell(fp));
        }
    }

    fclose(fp);
}

// Function to display disk usage in a human-readable format
void humanReadable(unsigned long long bytes) {
    if (bytes == 0)
        printf("0 bytes");
    else if (bytes < 1024)
        printf("%llu bytes", bytes);
    else if (bytes < 1048576)
        printf("%llu KB", bytes / 1024);
    else if (bytes < 1073741824)
        printf("%llu MB", bytes / 1048576);
    else if (bytes < 1099511627776)
        printf("%llu GB", bytes / 1073741824);
    else if (bytes < 1125899906842624)
        printf("%llu TB", bytes / 1099511627776);
    else
        printf("%llu PB", bytes / 1125899906842624);
}

// Main function
int main() {
    char* dir = "/";
    getDiskUsage(dir);

    unsigned long long total = 0;
    char* line = NULL;
    size_t len = 0;
    ssize_t read;

    // Open the disk usage file
    FILE* fp = fopen("/proc/self/mountinfo", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read the file line by line
    while ((read = getline(&line, &len, fp))!= -1) {
        // Parse the mount point from the line
        char* mountPoint = strtok(line, " ");
        if (mountPoint == NULL)
            continue;

        // Get the disk usage of the mount point
        getDiskUsage(mountPoint);

        // Get the total disk usage
        total += ftell(fp);
    }

    fclose(fp);

    // Display the total disk usage
    printf("Total disk usage: %llu bytes\n", total);

    // Display the disk usage in a human-readable format
    humanReadable(total);

    return 0;
}