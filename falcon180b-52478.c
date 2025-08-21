//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100

typedef struct {
    char name[50];
    int size;
    int type;
} File;

void createFile(File* files, int numFiles, char* name, int size, int type) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File already exists.\n");
            return;
        }
    }
    strcpy(files[numFiles].name, name);
    files[numFiles].size = size;
    files[numFiles].type = type;
    numFiles++;
}

void deleteFile(File* files, int numFiles, char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memmove(&files[i], &files[i+1], (numFiles-i-1)*sizeof(File));
            numFiles--;
            break;
        }
    }
}

void displayFiles(File* files, int numFiles) {
    int i;
    for (i = 0; i < numFiles; i++) {
        printf("%s %d bytes %s\n", files[i].name, files[i].size, (files[i].type == 0)? "Text" : "Binary");
    }
}

int main() {
    File files[MAX_FILES];
    int numFiles = 0;

    createFile(files, numFiles, "test.txt", 1024, 0);
    createFile(files, numFiles, "test.bin", 2048, 1);

    displayFiles(files, numFiles);

    deleteFile(files, numFiles, "test.txt");

    displayFiles(files, numFiles);

    return 0;
}