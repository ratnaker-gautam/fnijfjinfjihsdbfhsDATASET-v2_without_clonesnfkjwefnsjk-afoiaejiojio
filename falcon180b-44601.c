//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024
#define MAX_FILE_NAME 64

typedef struct {
    char name[MAX_FILE_NAME];
    char data[MAX_FILE_SIZE];
    int size;
} File;

File files[MAX_FILES];
int numFiles;

void init() {
    numFiles = 0;
}

int createFile(char* name, char* data, int size) {
    if (numFiles >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return -1;
    }

    strcpy(files[numFiles].name, name);
    strcpy(files[numFiles].data, data);
    files[numFiles].size = size;

    numFiles++;

    printf("File created successfully!\n");
    return 0;
}

int readFile(char* name) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File contents:\n%s\n", files[i].data);
            return 0;
        }
    }

    printf("File not found.\n");
    return -1;
}

int writeFile(char* name, char* data, int size) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            files[i].size = size;

            printf("File updated successfully!\n");
            return 0;
        }
    }

    printf("File not found.\n");
    return -1;
}

int deleteFile(char* name) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].data, '\0', MAX_FILE_SIZE);
            strcpy(files[i].name, "");
            files[i].size = 0;

            printf("File deleted successfully!\n");
            return 0;
        }
    }

    printf("File not found.\n");
    return -1;
}

int main() {
    init();

    createFile("test.txt", "Hello, world!", 13);
    readFile("test.txt");
    writeFile("test.txt", "Hello again, world!", 17);
    readFile("test.txt");
    deleteFile("test.txt");
    readFile("test.txt");

    return 0;
}