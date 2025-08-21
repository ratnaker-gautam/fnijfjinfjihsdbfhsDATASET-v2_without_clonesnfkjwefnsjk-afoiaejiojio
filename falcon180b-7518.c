//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_FILE_SIZE 1024
#define MAX_NUM_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char data[MAX_FILE_SIZE];
    int size;
} File;

File files[MAX_NUM_FILES];
int numFiles = 0;

void createFile(char* name) {
    if (numFiles >= MAX_NUM_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File already exists.\n");
            return;
        }
    }

    strcpy(files[numFiles].name, name);
    files[numFiles].size = 0;
    numFiles++;
}

void writeFile(char* name, char* data) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcat(files[i].data, data);
            files[i].size += strlen(data);
            break;
        }
    }
}

void readFile(char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s", files[i].data);
            break;
        }
    }
}

void deleteFile(char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LENGTH);
            memset(files[i].data, 0, MAX_FILE_SIZE);
            files[i].size = 0;
            break;
        }
    }
}

int main() {
    createFile("test.txt");
    writeFile("test.txt", "Hello, world!");
    readFile("test.txt");
    deleteFile("test.txt");

    return 0;
}