//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statvfs.h>
#include <unistd.h>

void displayDiskUsage(const char *mountPoint) {
    struct statvfs stat;

    // Get file system statistics
    if (statvfs(mountPoint, &stat) != 0) {
        perror("statvfs");
        return; // Return on failure
    }

    // Calculate total and available space
    unsigned long total = stat.f_blocks * stat.f_frsize;
    unsigned long free = stat.f_bfree * stat.f_frsize;
    unsigned long used = total - free;

    // Display results
    printf("Disk Usage for %s:\n", mountPoint);
    printf("Total space: %lu bytes\n", total);
    printf("Used space: %lu bytes\n", used);
    printf("Free space: %lu bytes\n\n", free);
}

void listDirectories(const char *path) {
    FILE *fp;
    char command[256];

    // Prepare command to list directory contents
    snprintf(command, sizeof(command), "ls -lh %s", path);
    printf("Listing contents of %s:\n", path);

    // Open pipe to run command
    if ((fp = popen(command, "r")) == NULL) {
        perror("popen");
        return;
    }

    // Read output a line at a time and print it
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }

    // Close the pipe
    pclose(fp);
    printf("\n");
}

void analyzeDisk(const char *mountPoint) {
    displayDiskUsage(mountPoint);
    listDirectories(mountPoint);
}

void displayHelp() {
    printf("Disk Space Analyzer Help:\n");
    printf("Usage: disk_analyzer <mount_point>\n");
    printf("Example: disk_analyzer /home/user\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayHelp();
        return EXIT_FAILURE;
    }

    const char *mountPoint = argv[1];

    // Change to the specified mount point
    if (chdir(mountPoint) != 0) {
        perror("chdir");
        return EXIT_FAILURE;
    }

    analyzeDisk(mountPoint);
    
    return EXIT_SUCCESS;
}