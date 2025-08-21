//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char contents[MAX_FILE_SIZE];
    int size;
} File;

int numFiles = 0;
File files[MAX_FILES];

void createFile(char* name, char* contents) {
    if (numFiles >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(files[numFiles].name, name);
    strcpy(files[numFiles].contents, contents);
    files[numFiles].size = strlen(contents);

    numFiles++;
}

void deleteFile(char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].contents, '\0', files[i].size);
            strcpy(files[i].name, "");
            files[i].size = 0;
            break;
        }
    }
}

void renameFile(char* oldName, char* newName) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, oldName) == 0) {
            strcpy(files[i].name, newName);
            break;
        }
    }
}

void displayFiles() {
    printf("File System:\n");
    printf("--------------------\n");
    int i;
    for (i = 0; i < numFiles; i++) {
        if (files[i].size > 0) {
            printf("%s (%d bytes)\n", files[i].name, files[i].size);
        }
    }
}

int main() {
    createFile("test.txt", "Hello, world!");
    displayFiles();

    renameFile("test.txt", "hello.txt");
    displayFiles();

    deleteFile("hello.txt");
    displayFiles();

    return 0;
}