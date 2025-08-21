//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME];
    char content[MAX_FILE_SIZE];
    int size;
} File;

File files[MAX_FILES];
int numFiles = 0;

void createFile(char* name, char* content) {
    if (numFiles >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return;
    }

    strcpy(files[numFiles].name, name);
    strcpy(files[numFiles].content, content);
    files[numFiles].size = strlen(content);

    numFiles++;
}

void deleteFile(char* name) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].content, 0, MAX_FILE_SIZE);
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

void printFile(char* name) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s:\n%s\n", files[i].name, files[i].content);
            break;
        }
    }
}

int main() {
    createFile("romeo.txt", "But, soft! what light through yonder window breaks?");
    createFile("juliet.txt", "It is the east, and Juliet is the sun.");
    printFile("romeo.txt");
    printFile("juliet.txt");

    renameFile("romeo.txt", "romeo_and_juliet.txt");
    printFile("romeo_and_juliet.txt");

    deleteFile("juliet.txt");

    return 0;
}