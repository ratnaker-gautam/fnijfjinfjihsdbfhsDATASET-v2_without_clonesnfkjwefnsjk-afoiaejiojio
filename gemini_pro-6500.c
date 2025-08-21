//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    char *path;
    long size;
    time_t timestamp;
} FileInfo;

typedef struct {
    char *name;
    int numFiles;
    FileInfo *files;
} BackupInfo;

int main() {
    // Create a new backup info struct
    BackupInfo backupInfo;
    backupInfo.name = "My Backup";
    backupInfo.numFiles = 0;
    backupInfo.files = NULL;

    // Add a few files to the backup info struct
    FileInfo fileInfo1;
    fileInfo1.name = "file1.txt";
    fileInfo1.path = "/home/user/file1.txt";
    fileInfo1.size = 1024;
    fileInfo1.timestamp = time(NULL);

    FileInfo fileInfo2;
    fileInfo2.name = "file2.txt";
    fileInfo2.path = "/home/user/file2.txt";
    fileInfo2.size = 2048;
    fileInfo2.timestamp = time(NULL);

    backupInfo.numFiles += 2;
    backupInfo.files = realloc(backupInfo.files, backupInfo.numFiles * sizeof(FileInfo));
    backupInfo.files[0] = fileInfo1;
    backupInfo.files[1] = fileInfo2;

    // Print the backup info struct
    printf("Backup Info:\n");
    printf("Name: %s\n", backupInfo.name);
    printf("Number of files: %d\n", backupInfo.numFiles);
    for (int i = 0; i < backupInfo.numFiles; i++) {
        printf("File %d:\n", i + 1);
        printf("Name: %s\n", backupInfo.files[i].name);
        printf("Path: %s\n", backupInfo.files[i].path);
        printf("Size: %ld\n", backupInfo.files[i].size);
        printf("Timestamp: %ld\n", backupInfo.files[i].timestamp);
    }

    // Free the memory allocated for the backup info struct
    free(backupInfo.name);
    for (int i = 0; i < backupInfo.numFiles; i++) {
        free(backupInfo.files[i].name);
        free(backupInfo.files[i].path);
    }
    free(backupInfo.files);

    return 0;
}