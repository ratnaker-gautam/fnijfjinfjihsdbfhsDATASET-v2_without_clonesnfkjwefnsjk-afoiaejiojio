//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILE_SIZE 1000
#define MAX_FILE_COUNT 10
#define MAX_FILE_NAME_LENGTH 20

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int fileCount = 0;
File files[MAX_FILE_COUNT];

void createFile(char* name, int size) {
    if (fileCount >= MAX_FILE_COUNT) {
        printf("Error: Maximum file count reached.\n");
        return;
    }

    for (int i = 0; i < fileCount; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(files[fileCount].name, name);
    files[fileCount].size = size;

    printf("File created: %s\n", name);
    fileCount++;
}

void deleteFile(char* name) {
    for (int i = 0; i < fileCount; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File deleted: %s\n", name);
            fileCount--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void readFile(char* name) {
    for (int i = 0; i < fileCount; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Contents of file %s:\n%s", name, files[i].content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void writeFile(char* name, char* content) {
    for (int i = 0; i < fileCount; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            printf("File written: %s\n", name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    createFile("test.txt", 10);
    writeFile("test.txt", "Hello, world!");
    readFile("test.txt");
    deleteFile("test.txt");

    return 0;
}