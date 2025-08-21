//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    int id;
} File;

int numFiles = 0;
File files[MAX_FILES];

void createFile(char* name, int size) {
    if (numFiles == MAX_FILES) {
        printf("Error: file system is full\n");
        return;
    }
    strcpy(files[numFiles].name, name);
    files[numFiles].size = size;
    files[numFiles].id = numFiles;
    numFiles++;
}

int findFile(char* name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            return files[i].id;
        }
    }
    return -1;
}

void deleteFile(int id) {
    for (int i = 0; i < numFiles; i++) {
        if (files[i].id == id) {
            numFiles--;
            for (int j = i; j < numFiles; j++) {
                files[j] = files[j + 1];
            }
            return;
        }
    }
}

void renameFile(int id, char* newName) {
    int index = findFile(files[id].name);
    if (index == -1) {
        printf("Error: file not found\n");
        return;
    }
    strcpy(files[index].name, newName);
}

int main() {
    createFile("test.txt", 10);
    createFile("another.txt", 20);
    int fileId1 = findFile("test.txt");
    int fileId2 = findFile("another.txt");
    printf("File IDs: %d, %d\n", fileId1, fileId2);
    renameFile(fileId1, "new.txt");
    printf("Renamed file ID %d to 'new.txt'\n", fileId1);
    deleteFile(fileId2);
    printf("Deleted file with ID %d\n", fileId2);
    return 0;
}