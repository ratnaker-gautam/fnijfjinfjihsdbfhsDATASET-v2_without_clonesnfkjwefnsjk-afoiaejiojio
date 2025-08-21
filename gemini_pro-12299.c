//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom error codes
enum errors {
    ERR_INVALID_INPUT = 1,
    ERR_MEMORY_ALLOCATION_FAILED = 2,
    ERR_FILE_NOT_FOUND = 3,
    ERR_FILE_OPEN_FAILED = 4,
    ERR_FILE_WRITE_FAILED = 5,
    ERR_FILE_READ_FAILED = 6,
    ERR_UNKNOWN = 99
};

// Custom error handling function
void handle_error(int error_code) {
    switch (error_code) {
        case ERR_INVALID_INPUT:
            printf("Error: Invalid input.\n");
            break;
        case ERR_MEMORY_ALLOCATION_FAILED:
            printf("Error: Memory allocation failed.\n");
            break;
        case ERR_FILE_NOT_FOUND:
            printf("Error: File not found.\n");
            break;
        case ERR_FILE_OPEN_FAILED:
            printf("Error: File open failed.\n");
            break;
        case ERR_FILE_WRITE_FAILED:
            printf("Error: File write failed.\n");
            break;
        case ERR_FILE_READ_FAILED:
            printf("Error: File read failed.\n");
            break;
        default:
            printf("Error: Unknown error.\n");
            break;
    }
}

// Function to demonstrate error handling
int main() {
    // Declare variables
    int *ptr;
    FILE *fptr;
    char buffer[100];

    // Try to allocate memory
    ptr = (int *)malloc(sizeof(int));
    if (ptr == NULL) {
        handle_error(ERR_MEMORY_ALLOCATION_FAILED);
        return 1;
    }

    // Try to open a file
    fptr = fopen("test.txt", "w");
    if (fptr == NULL) {
        handle_error(ERR_FILE_OPEN_FAILED);
        free(ptr);
        return 1;
    }

    // Try to write to the file
    if (fwrite(buffer, sizeof(buffer), 1, fptr) != 1) {
        handle_error(ERR_FILE_WRITE_FAILED);
        fclose(fptr);
        free(ptr);
        return 1;
    }

    // Try to close the file
    if (fclose(fptr) != 0) {
        handle_error(ERR_FILE_WRITE_FAILED);
        free(ptr);
        return 1;
    }

    // Free the allocated memory
    free(ptr);

    return 0;
}