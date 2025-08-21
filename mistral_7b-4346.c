//MISTRAL-7B DATASET v1.0 Category: File system simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define BLOCK_SIZE 1024

typedef struct File {
    char name[MAX_FILE_NAME];
    int isFree;
    char content[BLOCK_SIZE];
} File;

File fileSystem[MAX_FILES];

int createFile(char *fileName) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fileSystem[i].isFree) {
            strcpy(fileSystem[i].name, fileName);
            fileSystem[i].isFree = 0;
            return i;
        }
    }
    return -1;
}

int writeFile(int fileIndex, char *data, int length) {
    if (fileIndex < 0 || fileIndex >= MAX_FILES || fileSystem[fileIndex].isFree) {
        return -1;
    }

    int bytesWritten = write(open(fileSystem[fileIndex].name, O_WRONLY), data, length);
    if (bytesWritten < 0) {
        return -1;
    }

    memcpy(fileSystem[fileIndex].content, data, length);
    return bytesWritten;
}

int readFile(int fileIndex, char *buffer, int bufferSize) {
    if (fileIndex < 0 || fileIndex >= MAX_FILES || fileSystem[fileIndex].isFree) {
        return -1;
    }

    int bytesRead = read(open(fileSystem[fileIndex].name, O_RDONLY), buffer, bufferSize);
    if (bytesRead < 0) {
        return -1;
    }

    memcpy(fileSystem[fileIndex].content, buffer, bytesRead);
    return bytesRead;
}

int deleteFile(int fileIndex) {
    if (fileIndex < 0 || fileIndex >= MAX_FILES || fileSystem[fileIndex].isFree) {
        return -1;
    }

    unlink(fileSystem[fileIndex].name);
    fileSystem[fileIndex].isFree = 1;
    return 0;
}

int main() {
    for (int i = 0; i < MAX_FILES; i++) {
        fileSystem[i].isFree = 1;
    }

    int fileIndex = createFile("file1.txt");
    if (fileIndex < 0) {
        printf("Error creating file1.txt\n");
        return -1;
    }

    char data[] = "Hello, World!";
    int length = strlen(data) + 1;

    int bytesWritten = writeFile(fileIndex, data, length);
    if (bytesWritten < 0) {
        printf("Error writing to file1.txt\n");
        return -1;
    }

    char buffer[BLOCK_SIZE];
    int bytesRead = readFile(fileIndex, buffer, BLOCK_SIZE);
    if (bytesRead < 0) {
        printf("Error reading from file1.txt\n");
        return -1;
    }

    printf("Content of file1.txt:\n%s\n", buffer);

    deleteFile(fileIndex);

    return 0;
}