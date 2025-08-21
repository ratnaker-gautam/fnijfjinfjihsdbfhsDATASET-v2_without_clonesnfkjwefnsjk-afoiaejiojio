//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statvfs.h>

#define MAX_PATH_LEN 1024

void display_space_info(const char *path) {
    struct statvfs stat;

    // Get filesystem statistics
    if (statvfs(path, &stat) != 0) {
        perror("Failed to get filesystem statistics");
        return;
    }

    // Calculate space statistics
    unsigned long total_space = stat.f_blocks * stat.f_frsize; // Total size in bytes
    unsigned long free_space = stat.f_bfree * stat.f_frsize;   // Free size in bytes
    unsigned long used_space = total_space - free_space;       // Used size in bytes

    // Calculate in human-readable format
    printf("Disk space information for: %s\n", path);
    printf("Total space: %.2f GB\n", total_space / (1024.0 * 1024.0 * 1024.0));
    printf("Used space: %.2f GB\n", used_space / (1024.0 * 1024.0 * 1024.0));
    printf("Free space: %.2f GB\n", free_space / (1024.0 * 1024.0 * 1024.0));
    printf("----------------------------------------------------\n");
}

void analyze_directory(const char *path) {
    printf("Analyzing directory: %s\n", path);
    display_space_info(path);
    
    // Create a command to use 'du' to find space per subfolder
    char command[MAX_PATH_LEN + 50];
    snprintf(command, sizeof(command), "du -sh %s/* 2>/dev/null", path);
    
    printf("Space used by each subfolder:\n");
    
    // Execute the command
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return;
    }

    // Read the output a line at a time - output it.
    char buffer[256];
    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        printf("%s", buffer);
    }

    // Close the file pointer
    pclose(fp);
    printf("----------------------------------------------------\n");
}

void list_files(const char *directory) {
    printf("Listing files in directory: %s\n", directory);
    FILE *fp;
    char path[MAX_PATH_LEN];

    // Open the directory using 'ls -lh'
    snprintf(path, sizeof(path), "ls -lh %s 2>/dev/null", directory);
    fp = popen(path, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return;
    }

    // Read the output and print it
    printf("Files in %s:\n", directory);
    while (fgets(path, sizeof(path) - 1, fp) != NULL) {
        printf("%s", path);
    }

    // Close the file pointer
    pclose(fp);
    printf("----------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *target_path = argv[1];

    // Analyze the specified directory
    analyze_directory(target_path);
    list_files(target_path);

    return EXIT_SUCCESS;
}