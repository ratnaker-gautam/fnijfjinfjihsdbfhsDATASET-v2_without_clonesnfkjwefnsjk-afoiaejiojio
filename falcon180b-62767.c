//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 50
#define MAX_DATA_LEN 1000

typedef struct File {
    char name[MAX_FILE_NAME_LEN];
    char data[MAX_DATA_LEN];
    int size;
} File;

File files[MAX_FILES];
int numFiles = 0;

void createFile(char *name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File already exists.\n");
            return;
        }
    }
    strcpy(files[numFiles].name, name);
    files[numFiles].size = 0;
    numFiles++;
}

void writeToFile(char *name, char *data) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcat(files[i].data, data);
            files[i].size += strlen(data);
            printf("Data written to file.\n");
            return;
        }
    }
    printf("File not found.\n");
}

void readFromFile(char *name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Data: %s\n", files[i].data);
            return;
        }
    }
    printf("File not found.\n");
}

void deleteFile(char *name) {
    for (int i = 0; i < numFiles; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LEN);
            memset(files[i].data, 0, MAX_DATA_LEN);
            printf("File deleted.\n");
            return;
        }
    }
    printf("File not found.\n");
}

int main() {
    createFile("test.txt");
    writeToFile("test.txt", "Hello, world!");
    readFromFile("test.txt");
    deleteFile("test.txt");
    return 0;
}