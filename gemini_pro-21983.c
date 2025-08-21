//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int code;
    const char *message;
} Error;

Error errors[] = {
    { 1, "Invalid input" },
    { 2, "Memory allocation failed" },
    { 3, "File not found" },
    { 4, "Unexpected error" }
};

const char *get_error_message(int code) {
    for (int i = 0; i < sizeof(errors) / sizeof(Error); i++) {
        if (errors[i].code == code) {
            return errors[i].message;
        }
    }

    return "Unknown error";
}

int main() {
    // Simulate an error
    int error_code = 2;

    // Get the error message
    const char *error_message = get_error_message(error_code);

    // Print the error message
    printf("Error: %s\n", error_message);

    // Handle the error
    if (error_code == 2) {
        // Try to allocate memory again
        void *ptr = malloc(1024);
        if (ptr == NULL) {
            // Error handling code goes here
            printf("Error: Memory allocation failed again\n");
            return 1;
        }

        // Free the allocated memory
        free(ptr);
    } else {
        // Other error handling code goes here
        printf("Error: Unexpected error occurred\n");
        return 1;
    }

    return 0;
}