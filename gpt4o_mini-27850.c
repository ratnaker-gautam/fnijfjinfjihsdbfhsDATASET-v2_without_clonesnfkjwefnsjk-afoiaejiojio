//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define MAX_PATH_LENGTH 256

void handleError(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void backupFile(const char *sourceFilePath, const char *backupFilePath) {
    FILE *sourceFile = fopen(sourceFilePath, "rb");
    if (!sourceFile) {
        handleError("Failed to open source file");
    }

    FILE *backupFile = fopen(backupFilePath, "wb");
    if (!backupFile) {
        fclose(sourceFile);
        handleError("Failed to create backup file");
    }

    char buffer[BUFFER_SIZE];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, sourceFile)) > 0) {
        fwrite(buffer, 1, bytesRead, backupFile);
    }

    if (ferror(sourceFile)) {
        fclose(sourceFile);
        fclose(backupFile);
        handleError("Error reading from source file");
    }

    if (fclose(sourceFile) != 0) {
        fclose(backupFile);
        handleError("Failed to close source file");
    }

    if (fclose(backupFile) != 0) {
        handleError("Failed to close backup file");
    }

    printf("Backup of %s created at %s\n", sourceFilePath, backupFilePath);
}

void createDirectoryIfNotExists(const char *dirPath) {
    struct stat st = {0};
    
    if (stat(dirPath, &st) == -1) {
        if (mkdir(dirPath, 0700) == -1) {
            handleError("Failed to create backup directory");
        }
        printf("Directory %s created\n", dirPath);
    }
}

void backupFilesInDirectory(const char *sourceDir, const char *backupDir) {
    char sourceFilePath[MAX_PATH_LENGTH];
    char backupFilePath[MAX_PATH_LENGTH];

    // The following example assumes we're just backing up one hard-coded file
    // This area could be expanded to scan a directory for files
    strcpy(sourceFilePath, sourceDir);
    strcat(sourceFilePath, "/file_to_backup.txt");
    
    strcpy(backupFilePath, backupDir);
    strcat(backupFilePath, "/file_to_backup.txt");

    backupFile(sourceFilePath, backupFilePath);
}

int main() {
    char sourceDir[MAX_PATH_LENGTH];
    char backupDir[MAX_PATH_LENGTH];

    printf("Enter the source directory path: ");
    fgets(sourceDir, MAX_PATH_LENGTH, stdin);
    sourceDir[strcspn(sourceDir, "\n")] = 0; // Remove trailing newline

    printf("Enter the backup directory path: ");
    fgets(backupDir, MAX_PATH_LENGTH, stdin);
    backupDir[strcspn(backupDir, "\n")] = 0; // Remove trailing newline

    createDirectoryIfNotExists(backupDir);
    backupFilesInDirectory(sourceDir, backupDir);

    printf("Backup process completed!\n");

    return 0;
}