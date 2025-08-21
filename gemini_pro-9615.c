//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

// Custom error type
typedef enum {
    ERR_OK,
    ERR_INVALID_INPUT,
    ERR_MEMORY_ALLOC_FAILED,
    ERR_FILE_OPEN_FAILED,
    ERR_FILE_WRITE_FAILED,
    ERR_FILE_READ_FAILED,
    ERR_UNKNOWN
} ErrorCodes;

// Custom error handling function
void handle_error(ErrorCodes err) {
    const char *error_messages[] = {
        "No error",
        "Invalid input",
        "Memory allocation failed",
        "File open failed",
        "File write failed",
        "File read failed",
        "Unknown error"
    };

    fprintf(stderr, "Error: %s\n", error_messages[err]);

    // Perform cleanup actions based on the error code
    switch (err) {
        case ERR_INVALID_INPUT:
            // Free any allocated resources
            break;
        case ERR_MEMORY_ALLOC_FAILED:
            // Free any allocated memory
            break;
        case ERR_FILE_OPEN_FAILED:
        case ERR_FILE_WRITE_FAILED:
        case ERR_FILE_READ_FAILED:
            // Close any open files
            break;
        default:
            // No specific cleanup actions for unknown errors
            break;
    }

    // Terminate the program with an appropriate exit code
    exit(err);
}

int main() {
    // Example usage of the error handling function
    int *ptr = NULL;

    // Attempt to allocate memory
    ptr = malloc(sizeof(int));
    if (ptr == NULL) {
        handle_error(ERR_MEMORY_ALLOC_FAILED);
    }

    // Use the allocated memory
    *ptr = 42;

    // Free the allocated memory
    free(ptr);

    // No errors occurred, so exit with success code
    exit(ERR_OK);
}