//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 1024
#define MAX_LINE_LENGTH 256

// Structure to store information about a file
typedef struct {
    char *name; // File name
    int size; // File size in bytes
    int lines; // Number of lines in the file
} FileInfo;

// Function to read a file and store its contents in a struct
FileInfo readFile(char *filePath) {
    // Open the file in read mode
    FILE *file = fopen(filePath, "r");
    if (file == NULL) {
        // Handle error
        perror("Error opening file");
        return;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for the file contents
    char *fileContents = (char *)malloc(fileSize + 1);
    if (fileContents == NULL) {
        // Handle error
        perror("Error allocating memory for file contents");
        fclose(file);
        return;
    }

    // Read the file contents
    size_t bytesRead = fread(fileContents, 1, fileSize, file);
    if (bytesRead != fileSize) {
        // Handle error
        perror("Error reading file contents");
        free(fileContents);
        fclose(file);
        return;
    }

    // Close the file
    fclose(file);

    // Store the file contents in the struct
    FileInfo *fileInfo = (FileInfo *)malloc(sizeof(FileInfo));
    fileInfo->name = filePath;
    fileInfo->size = fileSize;
    fileInfo->lines = countLines(fileContents);
    return *fileInfo;
}

// Function to count the number of lines in a string
int countLines(char *string) {
    int lines = 0;
    for (char *ptr = string; *ptr != '\0'; ptr++) {
        if (*ptr == '\n') {
            lines++;
        }
    }
    return lines;
}

// Function to write a file
void writeFile(char *filePath, char *fileContents) {
    // Open the file in write mode
    FILE *file = fopen(filePath, "w");
    if (file == NULL) {
        // Handle error
        perror("Error opening file");
        return;
    }

    // Write the file contents
    fwrite(fileContents, 1, strlen(fileContents), file);

    // Close the file
    fclose(file);
}

// Example program
int main() {
    // Open the file "example.txt" for reading
    FileInfo fileInfo = readFile("example.txt");
    if (fileInfo.size == 0) {
        // Handle error
        printf("Error reading file\n");
        return 1;
    }

    // Print the file name and size
    printf("File name: %s\n", fileInfo.name);
    printf("File size: %d bytes\n", fileInfo.size);

    // Print the contents of the file
    for (int i = 0; i < fileInfo.lines; i++) {
        printf("%d: %s\n", i + 1, fileInfo.name + i * 10);
    }

    // Close the file
    free(fileInfo.name);

    // Open the file "example2.txt" for writing
    char *fileContents = "This is a new file contents.";
    writeFile("example2.txt", fileContents);

    // Close the file
    free(fileContents);

    return 0;
}