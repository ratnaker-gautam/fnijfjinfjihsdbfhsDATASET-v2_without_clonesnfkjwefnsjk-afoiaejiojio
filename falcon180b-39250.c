//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int index;
} File;

File files[MAX_FILES];
int numFiles = 0;

void createFile(char* name, int size) {
    if (numFiles >= MAX_FILES) {
        printf("Error: Cannot create file. Maximum number of files reached.\n");
        return;
    }

    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(files[numFiles].name, name);
    files[numFiles].size = size;
    files[numFiles].index = 0;

    numFiles++;
}

void deleteFile(char* name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            printf("File deleted successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

void openFile(char* name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            files[i].index = 0;
            printf("File opened successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

void writeFile(char* name, char* data, int size) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].index + size > files[i].size) {
                printf("Error: File is full.\n");
                return;
            }

            strncpy(files[i].name + files[i].index, data, size);
            files[i].index += size;

            printf("Data written successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

void readFile(char* name, char* data, int size) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].index + size > files[i].size) {
                printf("Error: File is empty.\n");
                return;
            }

            strncpy(data, files[i].name + files[i].index, size);
            files[i].index += size;

            printf("Data read successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    createFile("test.txt", 100);
    openFile("test.txt");
    writeFile("test.txt", "Hello, world!", 13);
    readFile("test.txt", "data", 100);
    deleteFile("test.txt");

    return 0;
}