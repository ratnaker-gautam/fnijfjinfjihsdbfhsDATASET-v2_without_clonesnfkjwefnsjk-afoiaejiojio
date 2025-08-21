//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 64
#define MAX_FILE_SIZE 1024
#define NUM_FILES 10

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char contents[MAX_FILE_SIZE];
    int size;
} File;

File files[NUM_FILES];
int numFiles = 0;

void init() {
    for (int i = 0; i < NUM_FILES; i++) {
        files[i].size = 0;
        strcpy(files[i].name, "");
        memset(files[i].contents, 0, MAX_FILE_SIZE);
    }
    numFiles = 0;
}

void createFile(char* name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(name, files[i].name) == 0) {
            printf("File already exists.\n");
            return;
        }
    }
    if (numFiles >= NUM_FILES) {
        printf("Maximum number of files reached.\n");
        return;
    }
    strcpy(files[numFiles].name, name);
    numFiles++;
}

void deleteFile(char* name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(name, files[i].name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LENGTH);
            memset(files[i].contents, 0, MAX_FILE_SIZE);
            numFiles--;
            return;
        }
    }
    printf("File not found.\n");
}

void writeToFile(char* name, char* contents) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(name, files[i].name) == 0) {
            strcpy(files[i].contents, contents);
            files[i].size = strlen(contents);
            return;
        }
    }
    printf("File not found.\n");
}

void readFromFile(char* name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(name, files[i].name) == 0) {
            printf("%s", files[i].contents);
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    init();
    createFile("test.txt");
    writeToFile("test.txt", "Hello, world!");
    readFromFile("test.txt");
    deleteFile("test.txt");
    return 0;
}