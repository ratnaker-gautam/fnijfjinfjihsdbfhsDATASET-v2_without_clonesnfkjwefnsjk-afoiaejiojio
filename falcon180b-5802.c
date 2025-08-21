//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_BACKUP_DIR_LENGTH 256
#define MAX_BACKUP_FILES 100

struct BackupFile {
    char fileName[MAX_FILE_NAME_LENGTH];
    time_t backupTime;
};

struct BackupDir {
    char dirName[MAX_BACKUP_DIR_LENGTH];
    int numFiles;
    struct BackupFile backupFiles[MAX_BACKUP_FILES];
};

void backupFile(struct BackupDir* backupDir, char* fileName) {
    struct BackupFile* backupFile = NULL;
    for (int i = 0; i < backupDir->numFiles; i++) {
        if (strcmp(backupDir->backupFiles[i].fileName, fileName) == 0) {
            backupFile = &backupDir->backupFiles[i];
            break;
        }
    }
    if (backupFile == NULL) {
        if (backupDir->numFiles >= MAX_BACKUP_FILES) {
            printf("Error: Backup directory is full.\n");
            return;
        }
        strcpy(backupFile->fileName, fileName);
        backupFile->backupTime = time(NULL);
        backupDir->numFiles++;
    } else {
        backupFile->backupTime = time(NULL);
    }
}

void listBackupFiles(struct BackupDir* backupDir) {
    printf("Backup files in %s:\n", backupDir->dirName);
    for (int i = 0; i < backupDir->numFiles; i++) {
        printf("%s (%ld)\n", backupDir->backupFiles[i].fileName, backupDir->backupFiles[i].backupTime);
    }
}

void main() {
    struct BackupDir backupDir;
    strcpy(backupDir.dirName, "backup");
    backupDir.numFiles = 0;
    mkdir(backupDir.dirName);

    while (1) {
        printf("Enter file name to backup (or type 'list' to list backup files, 'exit' to quit):\n");
        char input[MAX_FILE_NAME_LENGTH];
        scanf("%s", input);
        if (strcmp(input, "list") == 0) {
            listBackupFiles(&backupDir);
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            char fileName[MAX_FILE_NAME_LENGTH];
            strcat(fileName, backupDir.dirName);
            strcat(fileName, "/");
            strcat(fileName, input);
            backupFile(&backupDir, fileName);
        }
    }
}