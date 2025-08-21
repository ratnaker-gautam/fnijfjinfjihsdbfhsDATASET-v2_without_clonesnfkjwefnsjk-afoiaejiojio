//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILE_SIZE 1024
#define MAX_FILE_COUNT 100

typedef struct {
    char filename[32];
    char data[MAX_FILE_SIZE];
    int size;
} File;

File files[MAX_FILE_COUNT];
int fileCount = 0;

void createFile(char *filename) {
    strcpy(files[fileCount].filename, filename);
    files[fileCount].size = 0;
    fileCount++;
}

int getFileIndex(char *filename) {
    for (int i = 0; i < fileCount; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            return i;
        }
    }
    return -1;
}

void writeFile(char *filename, char *data, int size) {
    int index = getFileIndex(filename);
    if (index == -1) {
        printf("File not found.\n");
        return;
    }
    if (files[index].size + size > MAX_FILE_SIZE) {
        printf("File too large.\n");
        return;
    }
    strcpy(files[index].data + files[index].size, data);
    files[index].size += size;
}

void readFile(char *filename, char *buffer, int size) {
    int index = getFileIndex(filename);
    if (index == -1) {
        printf("File not found.\n");
        return;
    }
    if (files[index].size > size) {
        printf("Buffer too small.\n");
        return;
    }
    strcpy(buffer, files[index].data);
}

void deleteFile(char *filename) {
    int index = getFileIndex(filename);
    if (index == -1) {
        printf("File not found.\n");
        return;
    }
    strcpy(files[index].filename, "");
    files[index].size = 0;
}

int main() {
    createFile("test.txt");
    writeFile("test.txt", "Hello, world!", 13);
    char buffer[32];
    readFile("test.txt", buffer, 32);
    printf("%s\n", buffer);
    deleteFile("test.txt");
    return 0;
}