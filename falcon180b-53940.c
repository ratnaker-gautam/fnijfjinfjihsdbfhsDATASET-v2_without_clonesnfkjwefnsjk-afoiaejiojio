//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SYSTEM_SIZE 1000
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_CONTENTS_LENGTH 1000

struct File {
    char name[MAX_FILE_NAME_LENGTH];
    char contents[MAX_FILE_CONTENTS_LENGTH];
    int size;
};

struct FileSystem {
    struct File files[MAX_FILE_SYSTEM_SIZE];
    int numFiles;
};

void initializeFileSystem(struct FileSystem *fs) {
    fs->numFiles = 0;
}

int createFile(struct FileSystem *fs, char *name, char *contents) {
    if (fs->numFiles >= MAX_FILE_SYSTEM_SIZE) {
        printf("Error: File system is full.\n");
        return -1;
    }

    struct File *file = &fs->files[fs->numFiles];
    strcpy(file->name, name);
    strcpy(file->contents, contents);
    file->size = strlen(contents);

    fs->numFiles++;
    return 0;
}

int readFile(struct FileSystem *fs, char *name, char *buffer, int maxSize) {
    int i;
    for (i = 0; i < fs->numFiles; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            int size = fs->files[i].size;
            if (size > maxSize) {
                size = maxSize;
            }

            strncpy(buffer, fs->files[i].contents, size);
            buffer[size] = '\0';

            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int main() {
    struct FileSystem fs;
    initializeFileSystem(&fs);

    createFile(&fs, "test.txt", "This is a test file.");
    createFile(&fs, "example.txt", "Another example file.");

    char buffer[MAX_FILE_CONTENTS_LENGTH];
    readFile(&fs, "test.txt", buffer, MAX_FILE_CONTENTS_LENGTH);
    printf("Contents of test.txt:\n%s\n", buffer);

    readFile(&fs, "example.txt", buffer, MAX_FILE_CONTENTS_LENGTH);
    printf("Contents of example.txt:\n%s\n", buffer);

    return 0;
}