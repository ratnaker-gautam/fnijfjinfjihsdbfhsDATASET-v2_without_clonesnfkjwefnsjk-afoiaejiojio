//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 100000
#define MAX_NUM_FILES 100

typedef struct {
    char fileName[MAX_FILE_NAME_LENGTH];
    int fileSize;
    char fileContent[MAX_FILE_SIZE];
} File;

int numFiles = 0;
File files[MAX_NUM_FILES];

void createFile(char* fileName, int fileSize, char* fileContent) {
    if (numFiles >= MAX_NUM_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[numFiles].fileName, fileName);
    files[numFiles].fileSize = fileSize;
    strcpy(files[numFiles].fileContent, fileContent);

    numFiles++;
}

void deleteFile(char* fileName) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(fileName, files[i].fileName) == 0) {
            numFiles--;

            for (int j = i; j < numFiles; j++) {
                files[j] = files[j + 1];
            }

            break;
        }
    }
}

void readFile(char* fileName) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(fileName, files[i].fileName) == 0) {
            printf("File content: %s\n", files[i].fileContent);
            break;
        }
    }
}

void writeFile(char* fileName, char* fileContent) {
    int i;

    for (i = 0; i < numFiles; i++) {
        if (strcmp(fileName, files[i].fileName) == 0) {
            strcpy(files[i].fileContent, fileContent);
            printf("File content updated.\n");
            break;
        }
    }
}

int main() {
    createFile("test1.txt", 10, "Hello world!");
    createFile("test2.txt", 20, "Lorem ipsum dolor sit amet.");
    createFile("test3.txt", 30, "Consectetur adipiscing elit.");

    readFile("test1.txt");
    readFile("test2.txt");
    readFile("test3.txt");

    writeFile("test1.txt", "New content!");
    writeFile("test2.txt", "Updated content.");

    deleteFile("test3.txt");

    return 0;
}