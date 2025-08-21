//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1000
#define MAX_NUM_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int numFiles = 0;
File files[MAX_NUM_FILES];

void createFile(char* name, int size, char* content) {
    strcpy(files[numFiles].name, name);
    files[numFiles].size = size;
    strcpy(files[numFiles].content, content);
    numFiles++;
}

void deleteFile(char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            numFiles--;
            break;
        }
    }
}

void readFile(char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File name: %s\n", files[i].name);
            printf("File size: %d\n", files[i].size);
            printf("File content:\n%s\n", files[i].content);
            break;
        }
    }
}

void listFiles() {
    int i;
    for (i = 0; i < numFiles; i++) {
        printf("File name: %s\n", files[i].name);
        printf("File size: %d\n", files[i].size);
        printf("\n");
    }
}

int main() {
    createFile("test1.txt", 10, "Hello World!");
    createFile("test2.txt", 20, "This is a test file.");
    listFiles();
    readFile("test1.txt");
    deleteFile("test2.txt");
    listFiles();
    return 0;
}