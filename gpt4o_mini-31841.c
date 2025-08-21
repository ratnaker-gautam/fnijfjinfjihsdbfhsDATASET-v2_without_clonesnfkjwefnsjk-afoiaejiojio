//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defining a custom error code for better clarity
#define SUCCESS 0
#define FILE_OPEN_ERROR 1
#define FILE_READ_ERROR 2
#define FILE_WRITE_ERROR 3

// Function to gracefully handle errors
void handleError(int errorCode) {
    switch (errorCode) {
        case FILE_OPEN_ERROR:
            fprintf(stderr, "Error: Could not open the file. Please check the file path.\n");
            break;
        case FILE_READ_ERROR:
            fprintf(stderr, "Error: Could not read from the file.\n");
            break;
        case FILE_WRITE_ERROR:
            fprintf(stderr, "Error: Could not write to the file.\n");
            break;
        default:
            fprintf(stderr, "An unknown error has occurred.\n");
    }
}

// Function to read content from a file
void readFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        handleError(FILE_OPEN_ERROR);
        return;
    }
    
    char buffer[255];
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s", buffer);
    }
    
    if (ferror(file)) {
        handleError(FILE_READ_ERROR);
    }
    
    fclose(file);
}

// Function to write content to a file
void writeFile(const char *filename, const char *content) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        handleError(FILE_OPEN_ERROR);
        return;
    }
    
    if (fprintf(file, "%s", content) < 0) {
        handleError(FILE_WRITE_ERROR);
    } else {
        printf("Content written to %s successfully.\n", filename);
    }
    
    fclose(file);
}

// Function to demonstrate error handling through file operations
void fileOperations(const char *filename) {
    const char *content = "Welcome to peaceful programming with C!\n";
    
    // Writing to the file
    writeFile(filename, content);
    
    // Reading from the file
    printf("\nReading from the file:\n");
    readFile(filename);
}

int main() {
    const char *filename = "example.txt";
    
    printf("Starting peaceful file operations...\n");
    
    // Carry out file operations
    fileOperations(filename);
    
    printf("\nFile operations have been completed peacefully. Till next time...\n");
    return SUCCESS;
}