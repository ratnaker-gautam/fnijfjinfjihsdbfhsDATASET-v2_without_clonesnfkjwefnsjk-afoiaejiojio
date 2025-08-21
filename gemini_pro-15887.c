//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Error codes
enum {
    ERR_OK              = 0,
    ERR_INVALID_ARG     = 1,
    ERR_MEMORY_ALLOC    = 2,
    ERR_FILE_IO         = 3,
    ERR_INTERNAL        = 4
};

// Error strings
const char *error_messages[] = {
    "OK",
    "Invalid argument",
    "Memory allocation failed",
    "File I/O error",
    "Internal error"
};

// Error handling function
int handle_error(int errcode) {
    if (errcode == ERR_OK) {
        return 0;
    } else {
        fprintf(stderr, "Error: %s\n", error_messages[errcode]);
        return -1;
    }
}

// Main function
int main() {
    int errcode;

    // Example 1: Invalid argument
    errcode = handle_error(ERR_INVALID_ARG);

    // Example 2: Memory allocation failed
    int *ptr = (int *)malloc(sizeof(int));
    if (ptr == NULL) {
        errcode = handle_error(ERR_MEMORY_ALLOC);
    } else {
        free(ptr);
    }

    // Example 3: File I/O error
    FILE *fp = fopen("test.txt", "r");
    if (fp == NULL) {
        errcode = handle_error(ERR_FILE_IO);
    } else {
        fclose(fp);
    }

    // Example 4: Internal error
    errcode = handle_error(ERR_INTERNAL);

    // Example 5: No error
    errcode = handle_error(ERR_OK);

    return 0;
}