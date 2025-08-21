//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statvfs.h>

#define MAX_PATH_LENGTH 1024

// Function to calculate the size of a directory recursively
long long get_directory_size(const char *dir_path) {
    long long total_size = 0;
    FILE *fp;
    char command[MAX_PATH_LENGTH];
    char line[MAX_PATH_LENGTH];

    snprintf(command, sizeof(command), "du -sb \"%s\"", dir_path);
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return -1;
    }

    while (fgets(line, sizeof(line) - 1, fp) != NULL) {
        total_size += atoll(line); // Convert size to long long and sum
    }

    pclose(fp);
    return total_size;
}

// Function to get filesystem space information
void get_filesystem_info(const char *path) {
    struct statvfs stats;

    if (statvfs(path, &stats) != 0) {
        perror("statvfs");
        return;
    }

    unsigned long total = stats.f_blocks * stats.f_frsize;
    unsigned long free = stats.f_bfree * stats.f_frsize;
    unsigned long used = total - free;

    printf("Filesystem information for %s:\n", path);
    printf("Total Space: %lu bytes\n", total);
    printf("Used Space: %lu bytes\n", used);
    printf("Free Space: %lu bytes\n", free);
}

// Main function to analyze disk space
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *directory_path = argv[1];

    // Get and display filesystem information
    get_filesystem_info(directory_path);
    
    // Get and display size of the specified directory
    long long directory_size = get_directory_size(directory_path);
    if (directory_size >= 0) {
        printf("Size of directory '%s': %lld bytes\n", directory_path, directory_size);
    } else {
        fprintf(stderr, "Failed to calculate size for directory: %s\n", directory_path);
    }

    return EXIT_SUCCESS;
}