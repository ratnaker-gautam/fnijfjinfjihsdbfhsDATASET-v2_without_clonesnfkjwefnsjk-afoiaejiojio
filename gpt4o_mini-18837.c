//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define MAX_PATH_LENGTH 256

void displayWelcomeMessage() {
    printf("===============================================\n");
    printf("          WELCOME TO THE C FILE BACKUP        \n");
    printf("           Let's make some backups today!     \n");
    printf("===============================================\n\n");
}

void getFilePath(char *filePath) {
    printf("Please enter the path of the file you want to back up: ");
    fgets(filePath, MAX_PATH_LENGTH, stdin);
    filePath[strcspn(filePath, "\n")] = 0; // Remove newline character
}

void getBackupDirectory(char *backupDir) {
    printf("Please enter the backup directory path: ");
    fgets(backupDir, MAX_PATH_LENGTH, stdin);
    backupDir[strcspn(backupDir, "\n")] = 0; // Remove newline character
}

int fileExists(const char *filePath) {
    struct stat buffer;
    return (stat(filePath, &buffer) == 0);
}

void backupFile(const char *sourcePath, const char *destPath) {
    char buffer[BUFFER_SIZE];
    FILE *sourceFile = fopen(sourcePath, "rb");
    if (sourceFile == NULL) {
        perror("Error opening source file");
        return;
    }

    FILE *destFile = fopen(destPath, "wb");
    if (destFile == NULL) {
        perror("Error creating backup file");
        fclose(sourceFile);
        return;
    }

    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, sourceFile)) > 0) {
        fwrite(buffer, 1, bytesRead, destFile);
    }

    printf("File backed up successfully to: %s\n", destPath);

    fclose(sourceFile);
    fclose(destFile);
}

void createBackup(const char *filePath, const char *backupDir) {
    char backupFilePath[MAX_PATH_LENGTH];
    snprintf(backupFilePath, sizeof(backupFilePath), "%s/%s.bak", backupDir, strrchr(filePath, '/') ? strrchr(filePath, '/') + 1 : filePath);

    if (fileExists(filePath)) {
        backupFile(filePath, backupFilePath);
    } else {
        printf("The specified file does not exist: %s\n", filePath);
    }
}

int main() {
    displayWelcomeMessage();

    char sourceFilePath[MAX_PATH_LENGTH];
    char backupDirectory[MAX_PATH_LENGTH];

    getFilePath(sourceFilePath);
    getBackupDirectory(backupDirectory);
    
    // Create backup directory if it doesn't exist
    struct stat st = {0};
    if (stat(backupDirectory, &st) == -1) {
        mkdir(backupDirectory, 0700);
        printf("Backup directory created: %s\n", backupDirectory);
    } else {
        printf("Backup directory already exists: %s\n", backupDirectory);
    }

    createBackup(sourceFilePath, backupDirectory);

    printf("\nThank you for using the C File Backup System! Safe travels with your files!\n");
    return 0;
}