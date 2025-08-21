//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_SIZE 100
#define MAX_FILE_CONTENT_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME_SIZE];
    char content[MAX_FILE_CONTENT_SIZE];
    int size;
} File;

void createFile(File* file, char* name, char* content) {
    strcpy(file->name, name);
    strcpy(file->content, content);
    file->size = strlen(file->content);
}

void deleteFile(File* file) {
    memset(file, 0, sizeof(File));
}

void renameFile(File* file, char* newName) {
    strcpy(file->name, newName);
}

void copyFile(File* source, File* destination) {
    strcpy(destination->content, source->content);
    destination->size = source->size;
}

void moveFile(File* source, File* destination) {
    renameFile(source, destination->name);
    deleteFile(source);
}

void printFileContent(File* file) {
    printf("%s\n", file->content);
}

int main() {
    File file1, file2, file3;

    createFile(&file1, "file1.txt", "This is file 1.");
    createFile(&file2, "file2.txt", "This is file 2.");
    createFile(&file3, "file3.txt", "This is file 3.");

    printFileContent(&file1);
    printFileContent(&file2);
    printFileContent(&file3);

    renameFile(&file2, "file4.txt");

    printFileContent(&file2);

    moveFile(&file1, &file3);

    printFileContent(&file1);
    printFileContent(&file3);

    deleteFile(&file3);

    return 0;
}