//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_CONTENT_LENGTH 1000
#define MAX_BACKUP_FILES 10

typedef struct {
    char fileName[MAX_FILE_NAME_LENGTH];
    char fileContent[MAX_FILE_CONTENT_LENGTH];
} File;

typedef struct {
    File backupFiles[MAX_BACKUP_FILES];
    int numBackupFiles;
} BackupSystem;

void initBackupSystem(BackupSystem* backupSystem) {
    backupSystem->numBackupFiles = 0;
}

int addFileToBackupSystem(BackupSystem* backupSystem, char* fileName, char* fileContent) {
    if (backupSystem->numBackupFiles >= MAX_BACKUP_FILES) {
        printf("Error: Backup system is full.\n");
        return -1;
    }

    strcpy(backupSystem->backupFiles[backupSystem->numBackupFiles].fileName, fileName);
    strcpy(backupSystem->backupFiles[backupSystem->numBackupFiles].fileContent, fileContent);
    backupSystem->numBackupFiles++;

    return 0;
}

int restoreFileFromBackupSystem(BackupSystem* backupSystem, char* fileName) {
    for (int i = 0; i < backupSystem->numBackupFiles; i++) {
        if (strcmp(backupSystem->backupFiles[i].fileName, fileName) == 0) {
            printf("Restoring file: %s\n", fileName);
            printf("File content: %s\n", backupSystem->backupFiles[i].fileContent);
            return 0;
        }
    }

    printf("Error: File not found in backup system.\n");
    return -1;
}

int main() {
    BackupSystem backupSystem;
    initBackupSystem(&backupSystem);

    addFileToBackupSystem(&backupSystem, "file1.txt", "This is the content of file1.txt.");
    addFileToBackupSystem(&backupSystem, "file2.txt", "This is the content of file2.txt.");

    restoreFileFromBackupSystem(&backupSystem, "file1.txt");
    restoreFileFromBackupSystem(&backupSystem, "file2.txt");

    return 0;
}