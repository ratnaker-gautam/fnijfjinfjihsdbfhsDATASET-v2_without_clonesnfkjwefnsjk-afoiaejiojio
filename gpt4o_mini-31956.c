//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 50
#define CONTENT_LENGTH 256

typedef struct {
    char name[FILE_NAME_LENGTH];
    char content[CONTENT_LENGTH];
    int size;
} File;

typedef struct {
    File *files[MAX_FILES];
    int fileCount;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
}

int createFile(FileSystem *fs, const char *name, const char *content) {
    if (fs->fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return -1;
    }
    File *newFile = (File *)malloc(sizeof(File));
    if (newFile == NULL) {
        printf("Error: Memory allocation failed.\n");
        return -1;
    }
    strncpy(newFile->name, name, FILE_NAME_LENGTH);
    strncpy(newFile->content, content, CONTENT_LENGTH);
    newFile->size = strlen(content);
    
    fs->files[fs->fileCount++] = newFile;
    printf("File '%s' created successfully.\n", name);
    return 0;
}

int deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->fileCount; ++i) {
        if (strcmp(fs->files[i]->name, name) == 0) {
            free(fs->files[i]);
            fs->files[i] = fs->files[fs->fileCount - 1];
            fs->fileCount--;
            printf("File '%s' deleted successfully.\n", name);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

int readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->fileCount; ++i) {
        if (strcmp(fs->files[i]->name, name) == 0) {
            printf("Reading file '%s':\n", name);
            printf("Content: %s\n", fs->files[i]->content);
            return 0;
        }
    }
    printf("Error: File '%s' not found.\n", name);
    return -1;
}

void listFiles(FileSystem *fs) {
    printf("Listing files in the filesystem:\n");
    for (int i = 0; i < fs->fileCount; ++i) {
        printf("File[%d]: %s (Size: %d bytes)\n", i, fs->files[i]->name, fs->files[i]->size);
    }
}

void cleanUpFileSystem(FileSystem *fs) {
    for (int i = 0; i < fs->fileCount; ++i) {
        free(fs->files[i]);
    }
    fs->fileCount = 0;
    printf("File system cleaned up.\n");
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    createFile(&fs, "file1.txt", "This is the content of file 1.");
    createFile(&fs, "file2.txt", "Content for the second file.");
    createFile(&fs, "file3.txt", "Third file's content goes here.");
    
    listFiles(&fs);
    
    readFile(&fs, "file2.txt");
    
    deleteFile(&fs, "file1.txt");
    listFiles(&fs);
    
    readFile(&fs, "file1.txt"); // Attempt to read deleted file
    
    cleanUpFileSystem(&fs);
    return 0;
}