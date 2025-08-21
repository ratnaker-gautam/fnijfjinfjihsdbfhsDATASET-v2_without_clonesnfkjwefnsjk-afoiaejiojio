//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statvfs.h>

#define MAX_PATH 1024
#define BUFSIZE 4096

void printDiskUsage(const char *path, unsigned long long total, unsigned long long used, unsigned long long free) {
    printf("Disk usage for path: %s\n", path);
    printf("Total: %llu bytes\n", total);
    printf("Used: %llu bytes\n", used);
    printf("Free: %llu bytes\n", free);
}

void analyzeDirectory(const char *dir) {
    struct statvfs stat;

    // Get filesystem statistics
    if (statvfs(dir, &stat) != 0) {
        perror("statvfs");
        return;
    }

    unsigned long long total = stat.f_frsize * stat.f_blocks;
    unsigned long long free = stat.f_frsize * stat.f_bfree;
    unsigned long long used = total - free;

    printDiskUsage(dir, total, used, free);
}

void listFiles(const char *dir) {
    FILE *fp;
    char buffer[BUFSIZE];
    snprintf(buffer, sizeof(buffer), "ls -1 %s", dir);

    // Execute the command and open the pipe
    fp = popen(buffer, "r");
    if (fp == NULL) {
        perror("popen");
        return;
    }

    printf("Files in directory %s:\n", dir);
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        printf("- %s\n", buffer);
    }
    
    // Close the pipe
    if (pclose(fp) == -1) {
        perror("pclose");
    }
}

void analyzeDisk(const char *path) {
    printf("\nAnalyzing disk space for: %s\n", path);
    analyzeDirectory(path);
    listFiles(path);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    analyzeDisk(argv[1]);

    return EXIT_SUCCESS;
}