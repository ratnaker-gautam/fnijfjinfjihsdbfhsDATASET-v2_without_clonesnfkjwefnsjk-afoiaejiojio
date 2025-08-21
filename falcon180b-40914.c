//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size to backup (in bytes)
#define BACKUP_DIR "./backup" // Directory to store backups

typedef struct {
    char filename[100];
    time_t timestamp;
    int filesize;
} BackupFile;

void createBackupDirectory() {
    char cmd[50];
    sprintf(cmd, "mkdir -p %s", BACKUP_DIR);
    system(cmd);
}

void backupFile(BackupFile *file) {
    char backupFilename[100];
    sprintf(backupFilename, "%s/%s_%ld.bak", BACKUP_DIR, file->filename, file->timestamp);
    FILE *backupFile = fopen(backupFilename, "wb");
    if (backupFile == NULL) {
        printf("Error: Failed to create backup file %s\n", backupFilename);
        return;
    }
    FILE *originalFile = fopen(file->filename, "rb");
    if (originalFile == NULL) {
        printf("Error: Failed to open file %s\n", file->filename);
        fclose(backupFile);
        return;
    }
    char buffer[MAX_FILE_SIZE];
    int bytesRead;
    while ((bytesRead = fread(buffer, 1, MAX_FILE_SIZE, originalFile)) > 0) {
        fwrite(buffer, 1, bytesRead, backupFile);
    }
    fclose(originalFile);
    fclose(backupFile);
    printf("Backup of %s created successfully\n", file->filename);
}

void main() {
    createBackupDirectory();
    BackupFile file;
    strcpy(file.filename, "example.txt");
    time_t now = time(NULL);
    file.timestamp = now;
    file.filesize = 100; // Example file size
    backupFile(&file);
}