//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME 20
#define MAX_SIZE 512

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_SIZE];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->fileCount = 0;
}

int createFile(FileSystem *fs, const char *filename) {
    if (fs->fileCount >= MAX_FILES) {
        printf("Error: File limit reached!\n");
        return -1;
    }
    strncpy(fs->files[fs->fileCount].name, filename, MAX_FILENAME);
    fs->files[fs->fileCount].content[0] = '\0'; // Empty content
    fs->files[fs->fileCount].size = 0;
    fs->fileCount++;
    printf("File '%s' created successfully.\n", filename);
    return 0;
}

int writeFile(FileSystem *fs, const char *filename, const char *data) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            if (strlen(data) + fs->files[i].size >= MAX_SIZE) {
                printf("Error: Not enough space in file '%s'.\n", filename);
                return -1;
            }
            strcat(fs->files[i].content, data);
            fs->files[i].size += strlen(data);
            printf("Data written to '%s'.\n", filename);
            return 0;
        }
    }
    printf("Error: File '%s' not found!\n", filename);
    return -1;
}

void readFile(const FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            printf("Content of '%s':\n%s\n", filename, fs->files[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", filename);
}

void deleteFile(FileSystem *fs, const char *filename) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, filename) == 0) {
            for (int j = i; j < fs->fileCount - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->fileCount--;
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", filename);
}

void listFiles(const FileSystem *fs) {
    printf("Files in the system:\n");
    for (int i = 0; i < fs->fileCount; i++) {
        printf(" - %s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    FileSystem myFileSystem;
    initializeFileSystem(&myFileSystem);

    createFile(&myFileSystem, "file1.txt");
    createFile(&myFileSystem, "file2.txt");
    listFiles(&myFileSystem);

    writeFile(&myFileSystem, "file1.txt", "Hello, World!");
    readFile(&myFileSystem, "file1.txt");

    writeFile(&myFileSystem, "file1.txt", " Welcome to file system simulation.");
    readFile(&myFileSystem, "file1.txt");

    deleteFile(&myFileSystem, "file2.txt");
    listFiles(&myFileSystem);

    writeFile(&myFileSystem, "file3.txt", "This file does not exist yet.");
    createFile(&myFileSystem, "file3.txt");
    writeFile(&myFileSystem, "file3.txt", "Now it exists!");

    listFiles(&myFileSystem);
    readFile(&myFileSystem, "file3.txt");

    return 0;
}