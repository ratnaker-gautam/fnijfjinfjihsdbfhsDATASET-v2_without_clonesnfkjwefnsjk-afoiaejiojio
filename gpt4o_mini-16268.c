//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_FILENAME_LENGTH 256
#define MAX_DIR_LENGTH 256

void printInstructions() {
    printf("Welcome to the File Backup System!\n");
    printf("This program allows you to back up files easily.\n");
    printf("Please follow the instructions below:\n");
    printf("1. Enter the file you want to back up.\n");
    printf("2. Specify the backup directory.\n");
    printf("3. The program will create a copy of your file in the backup directory.\n");
    printf("Let's get started!\n");
}

int isFileExists(const char *filename) {
    struct stat buffer;   
    return (stat(filename, &buffer) == 0); 
}

void createBackup(const char *sourceFile, const char *backupDirectory) {
    char command[MAX_FILENAME_LENGTH + MAX_DIR_LENGTH + 10];

    // Create the backup command to copy the file
    snprintf(command, sizeof(command), "cp %s %s/", sourceFile, backupDirectory);

    // Execute the copy command
    int result = system(command);
    
    if (result == 0) {
        printf("Backup of '%s' created successfully in '%s'.\n", sourceFile, backupDirectory);
    } else {
        printf("Failed to create a backup of '%s'. Please check the paths and try again.\n", sourceFile);
    }
}

int main() {
    char sourceFile[MAX_FILENAME_LENGTH];
    char backupDirectory[MAX_DIR_LENGTH];

    printInstructions();

    printf("Enter the full path of the file to back up: ");
    fgets(sourceFile, sizeof(sourceFile), stdin);
    sourceFile[strcspn(sourceFile, "\n")] = 0; // Remove trailing newline

    if (!isFileExists(sourceFile)) {
        printf("Error: The file '%s' does not exist. Please check the path.\n", sourceFile);
        return 1;
    }

    printf("Enter the backup directory path: ");
    fgets(backupDirectory, sizeof(backupDirectory), stdin);
    backupDirectory[strcspn(backupDirectory, "\n")] = 0; // Remove trailing newline

    // Check if the directory exists; if not, create it
    if (isFileExists(backupDirectory)) {
        createBackup(sourceFile, backupDirectory);
    } else {
        printf("Backup directory '%s' does not exist. Creating it...\n", backupDirectory);
        char command[512];
        snprintf(command, sizeof(command), "mkdir -p %s", backupDirectory);
        system(command);
        createBackup(sourceFile, backupDirectory);
    }

    return 0;
}