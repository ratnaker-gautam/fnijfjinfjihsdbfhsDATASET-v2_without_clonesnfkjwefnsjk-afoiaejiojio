//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 100
#define MAX_FILE_SIZE 10000

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
    char data[MAX_FILE_SIZE];
} File;

File fileSystem[MAX_FILES];
int numFiles = 0;

void createFile(char* name) {
    if (numFiles >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return;
    }

    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(fileSystem[numFiles].name, name);
    fileSystem[numFiles].size = 0;
    numFiles++;
}

void writeFile(char* name, char* data, int size) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            if (fileSystem[i].size + size > MAX_FILE_SIZE) {
                printf("Error: File is too large.\n");
                return;
            }

            memcpy(&fileSystem[i].data[fileSystem[i].size], data, size);
            fileSystem[i].size += size;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void readFile(char* name, char* data, int size) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            if (fileSystem[i].size < size) {
                printf("Error: File is too small.\n");
                return;
            }

            memcpy(data, &fileSystem[i].data[0], size);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void deleteFile(char* name) {
    int i;
    for (i = 0; i < numFiles; i++) {
        if (strcmp(fileSystem[i].name, name) == 0) {
            memset(&fileSystem[i], 0, sizeof(File));
            numFiles--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    createFile("test.txt");
    writeFile("test.txt", "Hello, world!", 13);
    readFile("test.txt", "data", 100);
    printf("%s\n", "data");
    deleteFile("test.txt");

    return 0;
}