//MISTRAL-7B DATASET v1.0 Category: File Backup System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define MAX_FILE_NAME_LENGTH 256
#define BACKUP_DIR "./backup/"
#define BACKUP_EXT ".bkp"

struct file_metadata {
    char fileName[MAX_FILE_NAME_LENGTH];
    off_t fileSize;
    time_t backupTime;
};

void createBackup(char *fileName) {
    int sourceFileFD, targetFileFD;
    char targetFileName[MAX_FILE_NAME_LENGTH];
    struct file_metadata sourceFileMeta, targetFileMeta;

    sourceFileFD = open(fileName, O_RDONLY);
    if (sourceFileFD == -1) {
        perror("Error opening source file.");
        return;
    }

    fstat(sourceFileFD, &sourceFileMeta);

    strcpy(targetFileName, BACKUP_DIR);
    strcat(targetFileName, sourceFileMeta.fileName);
    strcat(targetFileName, BACKUP_EXT);

    targetFileFD = open(targetFileName, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (targetFileFD == -1) {
        perror("Error creating target file.");
        close(sourceFileFD);
        return;
    }

    fstat(targetFileFD, &targetFileMeta);

    // Write metadata to the backup file
    write(targetFileFD, &sourceFileMeta, sizeof(sourceFileMeta));

    // Read and write data to the backup file
    ssize_t bytesRead, bytesWritten;
    char buffer[1024];
    while ((bytesRead = read(sourceFileFD, buffer, sizeof(buffer))) > 0) {
        bytesWritten = write(targetFileFD, buffer, bytesRead);
        if (bytesWritten != bytesRead) {
            perror("Error writing to target file.");
            break;
        }
    }

    close(sourceFileFD);
    close(targetFileFD);

    printf("Backup created for %s.\n", sourceFileMeta.fileName);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_to_backup>\n", argv[0]);
        return 1;
    }

    createBackup(argv[1]);

    return 0;
}