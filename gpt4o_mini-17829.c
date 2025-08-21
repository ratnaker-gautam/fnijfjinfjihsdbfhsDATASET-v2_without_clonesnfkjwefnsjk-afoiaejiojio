//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_FILES 10
#define MAX_FILENAME_LENGTH 50
#define MAX_FILESIZE 1024

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILESIZE];
    int size;
    int used;
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

void initializeFileSystem(FileSystem* fs) {
    fs->fileCount = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].used = 0;
    }
}

void createFile(FileSystem* fs, const char* name) {
    if (fs->fileCount >= MAX_FILES) {
        printf("Error: Maximum file limit reached.\n");
        return;
    }
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].used && strcmp(fs->files[i].name, name) == 0) {
            printf("Error: File %s already exists.\n", name);
            return;
        }
    }
    strcpy(fs->files[fs->fileCount].name, name);
    fs->files[fs->fileCount].size = 0;
    fs->files[fs->fileCount].used = 1;
    fs->fileCount++;
    printf("File %s created.\n", name);
}

void writeFile(FileSystem* fs, const char* name, const char* content) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].used && strcmp(fs->files[i].name, name) == 0) {
            int contentLength = strlen(content);
            if (contentLength + fs->files[i].size > MAX_FILESIZE) {
                printf("Error: Not enough space in file %s.\n", name);
                return;
            }
            strcat(fs->files[i].content, content);
            fs->files[i].size += contentLength;
            printf("Wrote to file %s.\n", name);
            return;
        }
    }
    printf("Error: File %s not found.\n", name);
}

void readFile(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].used && strcmp(fs->files[i].name, name) == 0) {
            printf("Reading file %s:\n%s\n", name, fs->files[i].content);
            return;
        }
    }
    printf("Error: File %s not found.\n", name);
}

void deleteFile(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].used && strcmp(fs->files[i].name, name) == 0) {
            fs->files[i].used = 0;
            fs->fileCount--;
            printf("File %s deleted.\n", name);
            return;
        }
    }
    printf("Error: File %s not found.\n", name);
}

void listFiles(FileSystem* fs) {
    printf("Files in the system:\n");
    for (int i = 0; i < fs->fileCount; i++) {
        if (fs->files[i].used) {
            printf(" - %s (Size: %d)\n", fs->files[i].name, fs->files[i].size);
        }
    }
}

int main() {
    FileSystem myFileSystem;
    initializeFileSystem(&myFileSystem);

    createFile(&myFileSystem, "file1.txt");
    writeFile(&myFileSystem, "file1.txt", "Hello, World!\n");
    readFile(&myFileSystem, "file1.txt");
    listFiles(&myFileSystem);

    createFile(&myFileSystem, "file2.txt");
    writeFile(&myFileSystem, "file2.txt", "This is file 2.\n");
    readFile(&myFileSystem, "file2.txt");
    listFiles(&myFileSystem);

    deleteFile(&myFileSystem, "file1.txt");
    listFiles(&myFileSystem);

    return 0;
}