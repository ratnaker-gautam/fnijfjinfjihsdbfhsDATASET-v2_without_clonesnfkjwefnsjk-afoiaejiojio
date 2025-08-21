//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024
#define MAX_FILE_NUM 100

typedef struct {
    char name[32];
    char content[MAX_FILE_SIZE];
    int size;
} File;

File fileSystem[MAX_FILE_NUM];

int currentFileNum = 0;

void createFile(char* name) {
    strcpy(fileSystem[currentFileNum].name, name);
    fileSystem[currentFileNum].size = 0;
    currentFileNum++;
}

void writeToFile(char* name, char* content) {
    int i;
    for (i = 0; i < currentFileNum; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            strcat(fileSystem[i].content, content);
            fileSystem[i].size += strlen(content);
            break;
        }
    }
}

void readFromFile(char* name) {
    int i;
    for (i = 0; i < currentFileNum; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            printf("%s\n", fileSystem[i].content);
            break;
        }
    }
}

void deleteFile(char* name) {
    int i;
    for (i = 0; i < currentFileNum; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            memset(fileSystem[i].name, 0, sizeof(fileSystem[i].name));
            memset(fileSystem[i].content, 0, sizeof(fileSystem[i].content));
            fileSystem[i].size = 0;
            break;
        }
    }
}

int main() {
    createFile("test.txt");
    writeToFile("test.txt", "Hello, world!");
    readFromFile("test.txt");
    deleteFile("test.txt");

    return 0;
}