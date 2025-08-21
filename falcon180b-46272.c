//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_SIZE 64
#define MAX_FILE_SIZE 1024
#define MAX_NUM_FILES 100
#define MAX_DIR_NAME_SIZE 64
#define MAX_DIR_SIZE 50

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    char content[MAX_FILE_SIZE];
    int size;
} File;

typedef struct {
    char name[MAX_DIR_NAME_SIZE];
    int numFiles;
    File files[MAX_NUM_FILES];
} Directory;

void createDirectory(Directory *dir) {
    dir->numFiles = 0;
    strcpy(dir->name, "");
}

void createFile(File *file, char *name, char *content, int size) {
    strcpy(file->name, name);
    strcpy(file->content, content);
    file->size = size;
}

void addFileToDirectory(Directory *dir, File *file) {
    dir->files[dir->numFiles++] = *file;
}

int findFileInDirectory(Directory *dir, char *name) {
    int i;
    for (i = 0; i < dir->numFiles; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void displayDirectory(Directory *dir) {
    printf("Directory: %s\n", dir->name);
    printf("Number of files: %d\n", dir->numFiles);
    printf("Files:\n");
    int i;
    for (i = 0; i < dir->numFiles; i++) {
        printf("  %s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

void createFileSystem() {
    Directory rootDir;
    createDirectory(&rootDir);

    File file1;
    createFile(&file1, "file1.txt", "Hello World!", 11);
    addFileToDirectory(&rootDir, &file1);

    File file2;
    createFile(&file2, "file2.txt", "This is a test.", 15);
    addFileToDirectory(&rootDir, &file2);

    Directory dir1;
    createDirectory(&dir1);
    File file3;
    createFile(&file3, "file3.txt", "Test file in directory.", 18);
    addFileToDirectory(&dir1, &file3);
    addFileToDirectory(&rootDir, &dir1);

    displayDirectory(&rootDir);
}

int main() {
    createFileSystem();
    return 0;
}