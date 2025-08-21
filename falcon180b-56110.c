//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

struct File {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int permissions;
};

void createFile(struct File* file, char* name, int size, int permissions) {
    strcpy(file->name, name);
    file->size = size;
    file->permissions = permissions;
}

void deleteFile(struct File* file) {
    file->name[0] = '\0';
    file->size = 0;
    file->permissions = 0;
}

void listFiles(struct File* files, int numFiles) {
    printf("Files:\n");
    for (int i = 0; i < numFiles; i++) {
        if (files[i].name[0]!= '\0') {
            printf("%s (%d bytes) - permissions: %d\n", files[i].name, files[i].size, files[i].permissions);
        }
    }
}

int main() {
    struct File files[MAX_FILES];
    int numFiles = 0;

    createFile(&files[numFiles], "file1.txt", 1024, 0644);
    numFiles++;
    createFile(&files[numFiles], "file2.txt", 2048, 0755);
    numFiles++;
    createFile(&files[numFiles], "file3.txt", 4096, 0777);
    numFiles++;

    listFiles(files, numFiles);

    deleteFile(&files[1]);

    listFiles(files, numFiles);

    return 0;
}