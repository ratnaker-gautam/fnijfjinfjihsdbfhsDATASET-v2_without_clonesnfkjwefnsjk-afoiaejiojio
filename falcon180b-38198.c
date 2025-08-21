//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 1000
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int numFiles;
} FileSystem;

void initializeFileSystem(FileSystem* fs) {
    fs->numFiles = 0;
}

int createFile(FileSystem* fs, char* name, int size) {
    if (fs->numFiles >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return -1;
    }

    strcpy(fs->files[fs->numFiles].name, name);
    fs->files[fs->numFiles].size = size;
    fs->numFiles++;

    printf("File '%s' created successfully.\n", name);
    return 0;
}

int deleteFile(FileSystem* fs, char* name) {
    int i;

    for (i = 0; i < fs->numFiles; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            fs->numFiles--;
            printf("File '%s' deleted successfully.\n", name);
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int renameFile(FileSystem* fs, char* oldName, char* newName) {
    int i;

    for (i = 0; i < fs->numFiles; i++) {
        if (strcmp(fs->files[i].name, oldName) == 0) {
            strcpy(fs->files[i].name, newName);
            printf("File '%s' renamed to '%s' successfully.\n", oldName, newName);
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int main() {
    FileSystem fs;
    initializeFileSystem(&fs);

    createFile(&fs, "test.txt", 100);
    renameFile(&fs, "test.txt", "new_file.txt");
    deleteFile(&fs, "new_file.txt");

    return 0;
}