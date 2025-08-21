//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define MAX_PATH_LENGTH 256

void getTimestamp(char *buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, 64, "%Y-%m-%d_%H-%M-%S", t);
}

void backupFile(const char *source, const char *destination) {
    FILE *sourceFile = fopen(source, "rb");
    if (!sourceFile) {
        perror("Failed to open source file");
        exit(EXIT_FAILURE);
    }
    
    FILE *destFile = fopen(destination, "wb");
    if (!destFile) {
        perror("Failed to open destination file");
        fclose(sourceFile);
        exit(EXIT_FAILURE);
    }
    
    char buffer[BUFFER_SIZE];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, sourceFile)) > 0) {
        fwrite(buffer, 1, bytesRead, destFile);
    }

    fclose(sourceFile);
    fclose(destFile);
}

void generateBackupFilename(const char *source, char *backupName) {
    char timestamp[64];
    getTimestamp(timestamp);
    
    snprintf(backupName, MAX_PATH_LENGTH, "%s_%s.bak", source, timestamp);
}

int main() {
    char sourceFilePath[MAX_PATH_LENGTH];
    char backupFilePath[MAX_PATH_LENGTH];

    printf("Welcome to the C File Backup System!\n");

    // Get the source file path from the user
    printf("Enter the path of the file to backup: ");
    if (fgets(sourceFilePath, sizeof(sourceFilePath), stdin) == NULL) {
        perror("Failed to read input");
        exit(EXIT_FAILURE);
    }

    // Remove the newline character, if present
    sourceFilePath[strcspn(sourceFilePath, "\n")] = '\0';

    // Check if the source file exists
    if (access(sourceFilePath, F_OK) == -1) {
        perror("Source file does not exist");
        exit(EXIT_FAILURE);
    }

    // Generate the backup file name
    generateBackupFilename(sourceFilePath, backupFilePath);

    // Perform the backup
    backupFile(sourceFilePath, backupFilePath);

    printf("Backup successful! File saved as: %s\n", backupFilePath);

    return 0;
}