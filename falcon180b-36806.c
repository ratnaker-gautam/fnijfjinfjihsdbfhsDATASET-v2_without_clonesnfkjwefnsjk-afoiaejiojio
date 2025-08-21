//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_NUM_FILES 1000
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_SIZE];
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
        if (strcmp(name, files[i].name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(files[numFiles].name, name);
    files[numFiles].size = 0;
    numFiles++;
}

void writeToFile(char* name, char* content) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(name, files[i].name) == 0) {
            strcat(files[i].content, content);
            files[i].size += strlen(content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void readFromFile(char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(name, files[i].name) == 0) {
            printf("%s", files[i].content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void deleteFile(char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(name, files[i].name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LENGTH);
            memset(files[i].content, 0, MAX_FILE_SIZE);
            numFiles--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    createFile("test.txt");
    writeToFile("test.txt", "Hello, world!\n");
    readFromFile("test.txt");
    deleteFile("test.txt");

    return 0;
}