//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 50
#define MAX_CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int size;
} File;

typedef struct {
    char name[FILENAME_LENGTH];
    File files[MAX_FILES];
    int fileCount;
} Directory;

void createFile(Directory *dir, const char *fileName, const char *content) {
    if (dir->fileCount >= MAX_FILES) {
        printf("Directory is full, cannot create more files.\n");
        return;
    }
    strncpy(dir->files[dir->fileCount].name, fileName, FILENAME_LENGTH);
    strncpy(dir->files[dir->fileCount].content, content, MAX_CONTENT_LENGTH);
    dir->files[dir->fileCount].size = strlen(content);
    dir->fileCount++;
    printf("File '%s' created in directory '%s'.\n", fileName, dir->name);
}

void readFile(Directory *dir, const char *fileName) {
    for (int i = 0; i < dir->fileCount; i++) {
        if (strcmp(dir->files[i].name, fileName) == 0) {
            printf("Reading file '%s': \n%s\n", fileName, dir->files[i].content);
            return;
        }
    }
    printf("File '%s' not found in directory '%s'.\n", fileName, dir->name);
}

void deleteFile(Directory *dir, const char *fileName) {
    for (int i = 0; i < dir->fileCount; i++) {
        if (strcmp(dir->files[i].name, fileName) == 0) {
            for (int j = i; j < dir->fileCount - 1; j++) {
                dir->files[j] = dir->files[j + 1];
            }
            dir->fileCount--;
            printf("File '%s' deleted from directory '%s'.\n", fileName, dir->name);
            return;
        }
    }
    printf("File '%s' not found in directory '%s'.\n", fileName, dir->name);
}

void listFiles(Directory *dir) {
    if (dir->fileCount == 0) {
        printf("No files in directory '%s'.\n", dir->name);
        return;
    }
    printf("Files in directory '%s':\n", dir->name);
    for (int i = 0; i < dir->fileCount; i++) {
        printf(" - %s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

int main() {
    Directory myDirectory;
    strncpy(myDirectory.name, "MyDocuments", FILENAME_LENGTH);
    myDirectory.fileCount = 0;

    createFile(&myDirectory, "file1.txt", "This is the content of file 1.");
    createFile(&myDirectory, "file2.txt", "This is the content of file 2.");
    createFile(&myDirectory, "file3.txt", "Content for file 3 is here.");
    
    listFiles(&myDirectory);
    
    readFile(&myDirectory, "file2.txt");
    
    deleteFile(&myDirectory, "file1.txt");
    
    listFiles(&myDirectory);
    
    readFile(&myDirectory, "file1.txt"); // Attempt to read deleted file
    
    return 0;
}