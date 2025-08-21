//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void displayInstructions() {
    printf("=== Simple File Backup System ===\n");
    printf("This program allows you to create a backup of a specified file.\n");
    printf("Please follow the instructions below to use the system.\n");
    printf("1. Enter the full path of the source file to backup.\n");
    printf("2. Enter the directory path where you want to save the backup.\n");
    printf("3. The backup will be saved with the same filename in the chosen directory.\n");
    printf("==================================\n");
}

int backupFile(const char *sourceFilePath, const char *backupDir) {
    FILE *sourceFile = fopen(sourceFilePath, "rb");
    if (sourceFile == NULL) {
        perror("Error opening source file");
        return -1;
    }

    // Extract filename from source file path
    const char *filename = strrchr(sourceFilePath, '/');
    if (filename == NULL) {
        filename = sourceFilePath; // No '/' found, means it's just the name
    } else {
        filename++; // Move past the '/'
    }

    // Create full backup path
    char backupFilePath[256];
    snprintf(backupFilePath, sizeof(backupFilePath), "%s/%s", backupDir, filename);

    FILE *backupFile = fopen(backupFilePath, "wb");
    if (backupFile == NULL) {
        perror("Error creating backup file");
        fclose(sourceFile);
        return -1;
    }

    // Copy the content from the source file to the backup file
    char buffer[BUFFER_SIZE];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, sourceFile)) > 0) {
        fwrite(buffer, 1, bytesRead, backupFile);
    }

    fclose(sourceFile);
    fclose(backupFile);

    printf("Backup created successfully: %s\n", backupFilePath);
    return 0;
}

int main() {
    displayInstructions();

    char sourceFilePath[256];
    char backupDir[256];

    printf("Enter the source file path: ");
    fgets(sourceFilePath, sizeof(sourceFilePath), stdin);
    // Remove newline character from input
    sourceFilePath[strcspn(sourceFilePath, "\n")] = 0;

    printf("Enter the backup directory path: ");
    fgets(backupDir, sizeof(backupDir), stdin);
    // Remove newline character from input
    backupDir[strcspn(backupDir, "\n")] = 0;

    if (backupFile(sourceFilePath, backupDir) != 0) {
        fprintf(stderr, "Backup failed due to previous errors.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}