//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int size; // in bytes
    int isDirectory; // 1 if directory, 0 if file
} File;

typedef struct {
    char name[MAX_NAME_LEN];
    File* files[MAX_FILES];
    int fileCount;
} Directory;

Directory root;

void initFileSystem() {
    strcpy(root.name, "root");
    root.fileCount = 0;
}

void createFile(const char* name, int size) {
    if (root.fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached in the root directory.\n");
        return;
    }
    File* newFile = (File*)malloc(sizeof(File));
    if (newFile == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }
    strcpy(newFile->name, name);
    newFile->size = size;
    newFile->isDirectory = 0; // It's a file
    root.files[root.fileCount++] = newFile;
    printf("File '%s' of size %d byte(s) created successfully.\n", name, size);
}

void createDirectory(const char* name) {
    if (root.fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached in the root directory.\n");
        return;
    }
    File* newDir = (File*)malloc(sizeof(File));
    if (newDir == NULL) {
        printf("Error: Memory allocation failed.\n");
        return;
    }
    strcpy(newDir->name, name);
    newDir->size = 0; // Directories have no size
    newDir->isDirectory = 1; // It's a directory
    root.files[root.fileCount++] = newDir;
    printf("Directory '%s' created successfully.\n", name);
}

void listFiles() {
    printf("Listing files in directory '%s':\n", root.name);
    for (int i = 0; i < root.fileCount; i++) {
        printf("- %s (%s, %d byte(s))\n", root.files[i]->name, 
            root.files[i]->isDirectory ? "Directory" : "File", 
            root.files[i]->size);
    }
}

void deleteFile(const char* name) {
    for (int i = 0; i < root.fileCount; i++) {
        if (strcmp(root.files[i]->name, name) == 0) {
            free(root.files[i]);
            for (int j = i; j < root.fileCount - 1; j++) {
                root.files[j] = root.files[j + 1];
            }
            root.fileCount--;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void deleteDirectory(const char* name) {
    for (int i = 0; i < root.fileCount; i++) {
        if (strcmp(root.files[i]->name, name) == 0 && root.files[i]->isDirectory) {
            free(root.files[i]);
            for (int j = i; j < root.fileCount - 1; j++) {
                root.files[j] = root.files[j + 1];
            }
            root.fileCount--;
            printf("Directory '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("Error: Directory '%s' not found.\n", name);
}

void freeFileSystem() {
    for (int i = 0; i < root.fileCount; i++) {
        free(root.files[i]);
    }
}

int main() {
    initFileSystem();
    createFile("file1.txt", 1024);
    createFile("file2.txt", 2048);
    createDirectory("documents");
    createDirectory("pictures");
    listFiles();
    deleteFile("file1.txt");
    deleteDirectory("pictures");
    listFiles();
    freeFileSystem();
    return 0;
}