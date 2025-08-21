//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_SIZE 1024
#define MAX_FILES 100

// File structure
typedef struct {
    char filename[MAX_FILE_NAME_LEN];
    int filesize;
    char contents[MAX_FILE_SIZE];
} File;

// Directory structure
typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int numFiles;
    File files[MAX_FILES];
} Directory;

void createDirectory(Directory* dir, char* name) {
    strcpy(dir->name, name);
    dir->numFiles = 0;
}

void createFile(Directory* dir, char* filename, int filesize, char* contents) {
    File* file = &dir->files[dir->numFiles];
    strcpy(file->filename, filename);
    file->filesize = filesize;
    strcpy(file->contents, contents);
    dir->numFiles++;
}

void deleteFile(Directory* dir, char* filename) {
    int i;
    for (i = 0; i < dir->numFiles; i++) {
        if (strcmp(dir->files[i].filename, filename) == 0) {
            dir->numFiles--;
            break;
        }
    }
}

void printDirectory(Directory* dir) {
    printf("Directory: %s\n", dir->name);
    printf("Number of files: %d\n", dir->numFiles);
    int i;
    for (i = 0; i < dir->numFiles; i++) {
        printf("File %d:\n", i);
        printf("Filename: %s\n", dir->files[i].filename);
        printf("Filesize: %d\n", dir->files[i].filesize);
        printf("Contents:\n%s\n", dir->files[i].contents);
        printf("\n");
    }
}

int main() {
    Directory dir;
    createDirectory(&dir, "My Directory");

    createFile(&dir, "file1.txt", 10, "Hello World!");
    createFile(&dir, "file2.txt", 20, "Lorem Ipsum");

    printDirectory(&dir);

    deleteFile(&dir, "file1.txt");

    printDirectory(&dir);

    return 0;
}