//MISTRAL-7B DATASET v1.0 Category: File Backup System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_BACKUP_FILE_NAME_LENGTH 120

typedef struct {
    char fileName[MAX_FILE_NAME_LENGTH];
    char backupFileName[MAX_BACKUP_FILE_NAME_LENGTH];
} FileEntry;

FileEntry fileEntries[100];
int numFiles = 0;

void createBackupFile(const char* fileName) {
    FILE* sourceFile = fopen(fileName, "r");
    if (sourceFile == NULL) {
        printf("Error: Could not open file %s for reading.\n", fileName);
        return;
    }

    char backupFileName[MAX_BACKUP_FILE_NAME_LENGTH];
    strcpy(backupFileName, fileName);
    strcat(backupFileName, ".bak");

    FILE* backupFile = fopen(backupFileName, "w");
    if (backupFile == NULL) {
        printf("Error: Could not open file %s for writing.\n", backupFileName);
        fclose(sourceFile);
        return;
    }

    char buffer[1024];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, sizeof(char), sizeof(buffer), sourceFile)) > 0) {
        fwrite(buffer, sizeof(char), bytesRead, backupFile);
    }

    fclose(sourceFile);
    fclose(backupFile);

    printf("File %s backed up successfully to %s.\n", fileName, backupFileName);

    FileEntry newEntry;
    strcpy(newEntry.fileName, fileName);
    strcpy(newEntry.backupFileName, backupFileName);

    for (int i = 0; i < numFiles; i++) {
        if (strcmp(fileEntries[i].fileName, fileName) == 0) {
            printf("Error: File %s already backed up.\n", fileName);
            return;
        }
    }

    fileEntries[numFiles++] = newEntry;
}

int main() {
    createBackupFile("example.txt");
    createBackupFile("anotherExample.txt");
    createBackupFile("yetAnotherExample.txt");

    printf("Number of files: %d\n", numFiles);
    for (int i = 0; i < numFiles; i++) {
        printf("File %s backed up to %s\n", fileEntries[i].fileName, fileEntries[i].backupFileName);
    }

    return 0;
}