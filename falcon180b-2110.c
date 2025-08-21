//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 64
#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

int numFiles = 0;
File files[MAX_FILES];

void createFile(char* name, int size) {
    if (numFiles >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    strcpy(files[numFiles].name, name);
    files[numFiles].size = size;
    numFiles++;
}

void deleteFile(char* name) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            numFiles--;
            memmove(&files[i], &files[i+1], sizeof(File) * (numFiles - i - 1));
            break;
        }
    }
}

void writeFile(char* name, char* data) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            break;
        }
    }
}

void readFile(char* name) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File contents: %s\n", files[i].data);
            break;
        }
    }
}

int main() {
    createFile("test.txt", 10);
    writeFile("test.txt", "Hello world!");
    readFile("test.txt");
    deleteFile("test.txt");

    return 0;
}