//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILE_SIZE 1024
#define MAX_LINE_LENGTH 512

// Structure to hold information about a file
typedef struct {
    char *filename;
    size_t fileSize;
    size_t lineCount;
    size_t maxLineLength;
} FileInfo;

// Function to read a file and extract information about it
FileInfo readFile(const char *filename) {
    FileInfo fileInfo;

    // Open the file in read mode
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Unable to open file %s\n", filename);
        return fileInfo;
    }

    // Get the file size
    fileInfo.fileSize = ftell(file);
    if (fileInfo.fileSize == -1L) {
        printf("Error: Unable to determine file size\n");
        fclose(file);
        return fileInfo;
    }

    // Get the number of lines in the file
    fileInfo.lineCount = 0;
    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, file)) {
        fileInfo.lineCount++;
    }

    // Get the maximum line length
    fileInfo.maxLineLength = 0;
    for (size_t i = 0; i < fileInfo.lineCount; i++) {
        size_t len = strlen(buffer[i]);
        if (len > fileInfo.maxLineLength) {
            fileInfo.maxLineLength = len;
        }
    }

    // Close the file
    fclose(file);

    return fileInfo;
}

int main() {
    // Read the file and print information about it
    FileInfo fileInfo = readFile("example.txt");
    printf("File info:\n");
    printf("  File name: %s\n", fileInfo.filename);
    printf("  File size: %zu bytes\n", fileInfo.fileSize);
    printf("  Line count: %zu\n", fileInfo.lineCount);
    printf("  Max line length: %zu\n", fileInfo.maxLineLength);

    // Open the file in write mode and write a new line
    FILE *file = fopen("example.txt", "a");
    if (!file) {
        printf("Error: Unable to open file for writing\n");
        return 1;
    }
    fprintf(file, "Added a new line at %zu\n", fileInfo.lineCount);

    // Close the file
    fclose(file);

    return 0;
}