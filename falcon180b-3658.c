//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_CONTENTS_LENGTH 1000

// Struct to represent a file
typedef struct {
    char fileName[MAX_FILE_NAME_LENGTH];
    char fileContents[MAX_FILE_CONTENTS_LENGTH];
} File;

// Struct to represent the file system
typedef struct {
    int numFiles;
    File files[100];
} FileSystem;

// Function to initialize the file system
void initFileSystem(FileSystem* fs) {
    fs->numFiles = 0;
}

// Function to create a new file
void createFile(FileSystem* fs, char* fileName, char* fileContents) {
    if (fs->numFiles >= 100) {
        printf("File system is full.\n");
        return;
    }

    strcpy(fs->files[fs->numFiles].fileName, fileName);
    strcpy(fs->files[fs->numFiles].fileContents, fileContents);

    fs->numFiles++;
}

// Function to delete a file
void deleteFile(FileSystem* fs, char* fileName) {
    int i;
    for (i = 0; i < fs->numFiles; i++) {
        if (strcmp(fs->files[i].fileName, fileName) == 0) {
            memset(fs->files[i].fileName, 0, MAX_FILE_NAME_LENGTH);
            memset(fs->files[i].fileContents, 0, MAX_FILE_CONTENTS_LENGTH);

            fs->numFiles--;

            return;
        }
    }

    printf("File not found.\n");
}

// Function to list all files
void listFiles(FileSystem* fs) {
    int i;
    for (i = 0; i < fs->numFiles; i++) {
        printf("%s\n", fs->files[i].fileName);
    }
}

// Function to read the contents of a file
void readFile(FileSystem* fs, char* fileName, char* buffer, int bufferSize) {
    int i;
    for (i = 0; i < fs->numFiles; i++) {
        if (strcmp(fs->files[i].fileName, fileName) == 0) {
            strcpy(buffer, fs->files[i].fileContents);

            return;
        }
    }

    printf("File not found.\n");
}

// Function to write to a file
void writeFile(FileSystem* fs, char* fileName, char* newContents) {
    int i;
    for (i = 0; i < fs->numFiles; i++) {
        if (strcmp(fs->files[i].fileName, fileName) == 0) {
            strcpy(fs->files[i].fileContents, newContents);

            return;
        }
    }

    printf("File not found.\n");
}

int main() {
    FileSystem fs;
    initFileSystem(&fs);

    createFile(&fs, "test.txt", "Hello, world!");
    listFiles(&fs);
    readFile(&fs, "test.txt", (char*)malloc(100), 100);
    writeFile(&fs, "test.txt", "Hello again!");
    listFiles(&fs);

    return 0;
}