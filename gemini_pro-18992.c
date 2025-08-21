//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom error codes
enum errors {
    ERR_SUCCESS = 0,
    ERR_INVALID_ARGUMENT,
    ERR_MEMORY_ALLOCATION_FAILED,
    ERR_FILE_OPEN_FAILED,
    ERR_FILE_READ_FAILED,
    ERR_FILE_WRITE_FAILED,
    ERR_UNKNOWN
};

// Custom error handling function
void handle_error(int error_code) {
    switch (error_code) {
        case ERR_SUCCESS:
            printf("No errors.\n");
            break;
        case ERR_INVALID_ARGUMENT:
            printf("Invalid argument.\n");
            break;
        case ERR_MEMORY_ALLOCATION_FAILED:
            printf("Memory allocation failed.\n");
            break;
        case ERR_FILE_OPEN_FAILED:
            printf("File open failed.\n");
            break;
        case ERR_FILE_READ_FAILED:
            printf("File read failed.\n");
            break;
        case ERR_FILE_WRITE_FAILED:
            printf("File write failed.\n");
            break;
        default:
            printf("Unknown error.\n");
            break;
    }
}

// Function to simulate a file read operation
int read_file(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return ERR_FILE_OPEN_FAILED;
    }

    // Read the file
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        // Process the file contents...
    }

    // Close the file
    fclose(file);

    return ERR_SUCCESS;
}

// Function to simulate a file write operation
int write_file(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return ERR_FILE_OPEN_FAILED;
    }

    // Write the file
    fprintf(file, "Hello, world!\n");

    // Close the file
    fclose(file);

    return ERR_SUCCESS;
}

int main() {
    // Simulate a successful file read operation
    int error_code = read_file("input.txt");
    handle_error(error_code);

    // Simulate a failed file write operation
    error_code = write_file("output.txt");
    handle_error(error_code);

    return 0;
}