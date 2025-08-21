//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_STR_LEN 1024
#define MAX_ERR_MSG_LEN 256

// Structure to store error information
typedef struct {
    const char *msg;    // Error message
    int line;          // Line number where error occurred
    int col;           // Column number where error occurred
} Error;

// Function to print error message and exit
void fatal_error(const Error *err) {
    printf("FATAL ERROR: %s (%d, %d)\n", err->msg, err->line, err->col);
    abort();
}

// Function to handle errors and print error messages
void handle_error(const Error *err) {
    if (err->msg != NULL) {
        printf("Error: %s (%d, %d)\n", err->msg, err->line, err->col);
    } else {
        printf("Unknown error (%d, %d)\n", err->line, err->col);
    }
}

// Function to check if a string is not null and has a valid length
// Returns 1 if valid, 0 if not
int validate_string(const char *str) {
    if (str == NULL || strlen(str) == 0) {
        return 0;
    }
    return 1;
}

int main() {
    // Test 1: Pass a null string
    if (!validate_string(NULL)) {
        Error err = {NULL, 1, 1};
        handle_error(&err);
    }

    // Test 2: Pass an empty string
    const char *empty_str = "";
    if (!validate_string(empty_str)) {
        Error err = {NULL, 1, 1};
        handle_error(&err);
    }

    // Test 3: Pass a string with invalid length
    const char *long_str = "This is a very long string";
    if (!validate_string(long_str)) {
        Error err = {NULL, 1, 1};
        handle_error(&err);
    }

    // Test 4: Pass a string with valid length
    const char *short_str = "This is a short string";
    if (validate_string(short_str)) {
        printf("Valid string\n");
    } else {
        Error err = {NULL, 1, 1};
        handle_error(&err);
    }

    return 0;
}