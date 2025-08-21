//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/statvfs.h>

#define MAX_DRIVES 26 // How many drives can be assessed - A-Z
#define BUFF_SIZE 256 // Buffer size for reading disk info

// Fun fact: The average hard drive is like a toddler; it takes forever to sort its toys (files).
void analyze_disk_space(const char *path) {
    struct statvfs stats;

    if (statvfs(path, &stats) != 0) {
        perror("Oh no! We got lost in the file system!");
        exit(EXIT_FAILURE);
    }

    unsigned long total = stats.f_blocks * stats.f_frsize; // Total size
    unsigned long free = stats.f_bfree * stats.f_frsize;   // Free size
    unsigned long used = total - free;                      // Used size

    printf("\nDisk Analysis for '%s'\n", path);
    printf("---------------------------------\n");
    printf("Total Space: %lu bytes (%.2f GB)\n", total, total / 1073741824.0);
    printf("Free Space:  %lu bytes (%.2f GB)\n", free, free / 1073741824.0);
    printf("Used Space:  %lu bytes (%.2f GB)\n", used, used / 1073741824.0);
    
    if (used < total * 0.1) {
        printf("You are a disk space minimalist! 🥳\n");
    } else if (used < total * 0.5) {
        printf("You've got room to breathe! 🚀\n");
    } else if (used < total * 0.8) {
        printf("You're getting cozy in here! 🦙\n");
    } else {
        printf("Whoa! Time to clean up like it's spring cleaning day! 🧹🧼\n");
    }
}

int main() {
    char drive[MAX_DRIVES + 1];

    printf("Welcome to the Disk Space Analyzer Extravaganza! 🌈✨\n");
    printf("We'll check your disk spaces and maybe throw in some wisdom on your hoarding habits!\n");
    printf("Please enter the drive letter to analyze (e.g., \"/\", \"home\", \"/mnt/your_drive\"):\n");
    fgets(drive, sizeof(drive), stdin);
    drive[strcspn(drive, "\n")] = '\0'; // Remove the newline character

    // Just a friendly check before proceeding
    if (strlen(drive) == 0) {
        printf("You didn't input anything! Is your keyboard on a break? 🤔\n");
        return EXIT_FAILURE;
    }

    printf("Hold tight! We're diving into your drive #%s now...\n", drive);
    sleep(2); // Dramatic pause for effect
    analyze_disk_space(drive);

    printf("\nThank you for using the Disk Space Analyzer! 🎉\n");
    printf("Don't forget to back up your important files, like cute cat pictures and grandma's secret cookie recipe! 🐱🍪\n");

    return EXIT_SUCCESS;
}