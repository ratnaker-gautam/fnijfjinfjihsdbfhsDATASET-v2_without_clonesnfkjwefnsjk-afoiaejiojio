//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME_LEN 256
#define BUFFER_SIZE 1024

// Function prototypes
void backupFile(const char *source);
void logBackup(const char *source, const char *destination);

int main() {
    // The surprise begins here.
    char source[MAX_FILENAME_LEN];
    char response;

    printf("Welcome to the Snacktastic File Backup System!\n");
    printf("What file would you like to back up? Enter file path: ");
    fgets(source, MAX_FILENAME_LEN, stdin);
    
    // Remove newline character
    source[strcspn(source, "\n")] = '\0';

    printf("You entered: %s\n", source);
    printf("Are you sure you want to back up this file? (y/n): ");
    response = getchar();

    if (response == 'y' || response == 'Y') {
        backupFile(source);
    } else {
        printf("Alright, we'll leave it to its fate!\n");
    }

    printf("Thank you for using the Snacktastic File Backup System! Bye!\n");
    return 0;
}

void backupFile(const char *source) {
    // Creating a destination filename
    char destination[MAX_FILENAME_LEN];
    snprintf(destination, sizeof(destination), "%s.bak", source);

    FILE *srcFile = fopen(source, "rb");
    if (srcFile == NULL) {
        fprintf(stderr, "Oops! Couldn't open the source file: %s\n", source);
        return;
    }

    FILE *destFile = fopen(destination, "wb");
    if (destFile == NULL) {
        fprintf(stderr, "Oh no! Couldn't create backup file: %s\n", destination);
        fclose(srcFile);
        return;
    }

    // Now for the thrilling copying action!
    char buffer[BUFFER_SIZE];
    size_t bytesRead;

    printf("Backing up your file... Hold tight! 🚀\n");

    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, srcFile)) > 0) {
        fwrite(buffer, 1, bytesRead, destFile);
    }

    printf("Backup completed! Your file is now safe in %s\n", destination);
    
    logBackup(source, destination);

    fclose(srcFile);
    fclose(destFile);
}

void logBackup(const char *source, const char *destination) {
    FILE *logFile = fopen("backup_log.txt", "a");
    if (logFile == NULL) {
        fprintf(stderr, "Whoa! Couldn't open log file for writing.\n");
        return;
    }

    fprintf(logFile, "File %s backed up as %s\n", source, destination);
    fclose(logFile);

    printf("Your backup has been logged. We won’t forget! 📝\n");
}