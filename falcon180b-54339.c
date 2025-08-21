//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char content[MAX_FILE_SIZE];
} File;

int numFiles = 0;
File files[MAX_FILES];

void createFile(char* name, int size, char* content) {
    if (numFiles >= MAX_FILES) {
        printf("Error: Maximum number of files reached\n");
        return;
    }
    
    strncpy(files[numFiles].name, name, MAX_FILE_NAME_LENGTH);
    files[numFiles].size = size;
    strncpy(files[numFiles].content, content, MAX_FILE_SIZE);
    
    numFiles++;
}

void deleteFile(char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            numFiles--;
            printf("File '%s' deleted\n", name);
            return;
        }
    }
    
    printf("File not found\n");
}

void renameFile(char* oldName, char* newName) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, oldName) == 0) {
            strncpy(files[i].name, newName, MAX_FILE_NAME_LENGTH);
            printf("File '%s' renamed to '%s'\n", oldName, newName);
            return;
        }
    }
    
    printf("File not found\n");
}

void readFile(char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File '%s' contents:\n%s\n", name, files[i].content);
            return;
        }
    }
    
    printf("File not found\n");
}

void writeFile(char* name, char* content) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strncpy(files[i].content, content, MAX_FILE_SIZE);
            printf("File '%s' updated\n", name);
            return;
        }
    }
    
    printf("File not found\n");
}

int main() {
    createFile("test.txt", 10, "Hello World!");
    readFile("test.txt");
    writeFile("test.txt", "Hello Invasive Programming!");
    readFile("test.txt");
    deleteFile("test.txt");
    renameFile("test.txt", "test2.txt");
    createFile("test2.txt", 5, "New File");
    readFile("test2.txt");
    deleteFile("test2.txt");
    return 0;
}