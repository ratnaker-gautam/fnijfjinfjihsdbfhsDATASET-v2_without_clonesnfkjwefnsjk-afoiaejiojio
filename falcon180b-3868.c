//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[20];
    int size;
    char data[MAX_FILE_SIZE];
} File;

int numFiles = 0;
File files[MAX_FILES];

int createFile(char *name, int size) {
    if (numFiles >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return -1;
    }

    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return -1;
        }
    }

    strcpy(files[numFiles].name, name);
    files[numFiles].size = size;
    memset(files[numFiles].data, 0, MAX_FILE_SIZE);

    numFiles++;

    return 0;
}

int readFile(char *name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File %s:\n", name);
            printf("%s", files[i].data);
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int writeFile(char *name, char *data) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].data, data);
            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int deleteFile(char *name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].data, 0, MAX_FILE_SIZE);
            strcpy(files[i].name, "");
            numFiles--;

            return 0;
        }
    }

    printf("Error: File not found.\n");
    return -1;
}

int main() {
    createFile("test.txt", 10);
    writeFile("test.txt", "Hello, world!");
    readFile("test.txt");
    deleteFile("test.txt");

    return 0;
}