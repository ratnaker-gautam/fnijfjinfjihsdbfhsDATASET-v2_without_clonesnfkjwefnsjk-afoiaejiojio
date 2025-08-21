//MISTRAL-7B DATASET v1.0 Category: File system simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_FILE_NAME 50
#define MAX_FILES 20
#define MAX_DIR_ENTRIES 50

typedef struct {
    char name[MAX_FILE_NAME];
    int isFile;
    int size;
} FileSystemEntry;

FileSystemEntry directory[MAX_DIR_ENTRIES];
int numFiles = 0;

void createFile(char *fileName, int initialSize) {
    if (numFiles >= MAX_FILES) {
        printf("Error: Cannot create file, maximum number of files reached.\n");
        return;
    }

    strcpy(directory[numFiles].name, fileName);
    directory[numFiles].isFile = 1;
    directory[numFiles].size = initialSize;
    numFiles++;
}

void deleteFile(char *fileName) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(directory[i].name, fileName) == 0) {
            memmove(&directory[i], &directory[i + 1], (numFiles - i - 1) * sizeof(FileSystemEntry));
            numFiles--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void renameFile(char *oldFileName, char *newFileName) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(directory[i].name, oldFileName) == 0) {
            strcpy(directory[i].name, newFileName);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void displayDirectory() {
    int i;

    printf("--------------------------------------------------\n");
    printf("| File Name | Type  | Size  |\n");
    printf("--------------------------------------------------\n");

    for (i = 0; i < numFiles; i++) {
        printf("| %-20s | %-5s | %d |\n", directory[i].name, directory[i].isFile ? "File" : "Directory", directory[i].size);
    }

    printf("--------------------------------------------------\n");
}

int main() {
    createFile("file1.txt", 10);
    createFile("file2.txt", 20);
    displayDirectory();

    deleteFile("file1.txt");
    displayDirectory();

    renameFile("file2.txt", "newfile.txt");
    displayDirectory();

    return 0;
}