//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_SIZE 100
#define MAX_FILE_SIZE 1000000

typedef struct {
    char fileName[MAX_FILE_NAME_SIZE];
    char fileContent[MAX_FILE_SIZE];
    int fileSize;
} File;

void backupFile(File *file) {
    FILE *backupFile;
    backupFile = fopen("backup.txt", "a");
    if (backupFile == NULL) {
        printf("Error: Failed to open backup file\n");
        exit(1);
    }
    fprintf(backupFile, "%s\n", file->fileContent);
    fclose(backupFile);
    printf("File backed up successfully!\n");
}

int main() {
    File file;
    char input[MAX_FILE_SIZE];
    int i = 0;
    char c;

    printf("Enter file name: ");
    while ((c = getchar())!= '\n') {
        if (isalpha(c)) {
            file.fileName[i++] = tolower(c);
        } else {
            printf("Error: Invalid file name\n");
            exit(1);
        }
    }
    file.fileName[i] = '\0';

    FILE *filePtr;
    filePtr = fopen(file.fileName, "r");
    if (filePtr == NULL) {
        printf("Error: File not found\n");
        exit(1);
    }

    while (fgets(input, MAX_FILE_SIZE, filePtr)!= NULL) {
        strcat(file.fileContent, input);
    }

    fclose(filePtr);
    file.fileSize = strlen(file.fileContent);

    printf("File name: %s\n", file.fileName);
    printf("File size: %d bytes\n", file.fileSize);

    backupFile(&file);

    return 0;
}