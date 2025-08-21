//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: random
#include <stdio.h>
#include <stdlib.h>

// Define the error codes
enum errors {
    NO_ERROR,
    FILE_NOT_FOUND,
    INVALID_DATA,
    MEMORY_ERROR,
    OTHER_ERROR
};

// Define the error messages
const char *error_messages[] = {
    "No error",
    "File not found",
    "Invalid data",
    "Memory error",
    "Other error"
};

// Print the error message
void print_error(int error) {
    if (error < 0 || error >= OTHER_ERROR) {
        error = OTHER_ERROR;
    }
    printf("Error: %s\n", error_messages[error]);
}

// Simple error handling example
int main() {
    // Open a file
    FILE *file = fopen("test.txt", "r");
    if (file == NULL) {
        // Print the error message and exit
        print_error(FILE_NOT_FOUND);
        return FILE_NOT_FOUND;
    }

    // Read the file
    char buffer[100];
    if (fgets(buffer, sizeof(buffer), file) == NULL) {
        // Print the error message and exit
        print_error(INVALID_DATA);
        return INVALID_DATA;
    }

    // Close the file
    if (fclose(file) != 0) {
        // Print the error message and exit
        print_error(OTHER_ERROR);
        return OTHER_ERROR;
    }

    // Return success
    return NO_ERROR;
}