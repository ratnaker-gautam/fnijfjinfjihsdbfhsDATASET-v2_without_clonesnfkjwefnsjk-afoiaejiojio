//Gemma-7B DATASET v1.0 Category: File handling ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

typedef struct FileHandler {
    FILE *fp;
    char buffer[MAX_BUFFER_SIZE];
    int readPos;
    int writePos;
} FileHandler;

void fileHandlerInit(FileHandler *handler, const char *filename) {
    handler->fp = fopen(filename, "r+b");
    handler->readPos = 0;
    handler->writePos = 0;

    if (handler->fp == NULL) {
        perror("Error opening file");
        exit(1);
    }
}

void fileHandlerWrite(FileHandler *handler, const char *data, int len) {
    int remainingSpace = MAX_BUFFER_SIZE - handler->writePos;

    if (len > remainingSpace) {
        printf("Error: data length exceeds available space.\n");
        return;
    }

    memcpy(handler->buffer + handler->writePos, data, len);
    handler->writePos += len;

    if (handler->writePos == handler->readPos) {
        fileHandlerFlush(handler);
    }
}

void fileHandlerFlush(FileHandler *handler) {
    fwrite(handler->buffer, 1, handler->writePos - handler->readPos, handler->fp);
    handler->readPos = handler->writePos;
}

void fileHandlerClose(FileHandler *handler) {
    fclose(handler->fp);
}

int main() {
    FileHandler handler;
    fileHandlerInit(&handler, "test.txt");

    fileHandlerWrite(&handler, "Hello, world!", 13);
    fileHandlerWrite(&handler, "This is a file", 12);

    fileHandlerFlush(&handler);

    fileHandlerClose(&handler);

    return 0;
}