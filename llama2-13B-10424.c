//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdarg.h>

#define MAX_ERROR_LEN 1024
#define MAX_ARGS 8

typedef enum {
    SUCCESS,
    FAILED,
    INVALID_ARG,
    OUT_OF_MEMORY
} error_t;

static void handle_error(error_t err, const char *fmt, ...) {
    va_list args;
    char error_msg[MAX_ERROR_LEN];

    va_start(args, fmt);
    vsnprintf(error_msg, MAX_ERROR_LEN, fmt, args);
    va_end(args);

    switch (err) {
        case SUCCESS:
            break;
        case FAILED:
            fprintf(stderr, "Error: %s\n", error_msg);
            exit(EXIT_FAILURE);
        case INVALID_ARG:
            fprintf(stderr, "Invalid argument: %s\n", error_msg);
            exit(EXIT_FAILURE);
        case OUT_OF_MEMORY:
            fprintf(stderr, "Out of memory: %s\n", error_msg);
            exit(EXIT_FAILURE);
        default:
            fprintf(stderr, "Unknown error: %s\n", error_msg);
            exit(EXIT_FAILURE);
    }
}

int main() {
    int i = 0;
    char *str = NULL;

    // Test 1: NULL pointer
    handle_error(INVALID_ARG, "Invalid argument %p", NULL);

    // Test 2: Non-NULL pointer with invalid format
    str = "Hello, world!";
    handle_error(INVALID_ARG, "Invalid format for %s", str);

    // Test 3: Non-NULL pointer with valid format
    str = "Hello, world!";
    handle_error(SUCCESS, "Hello, world!");

    // Test 4: Out of memory
    str = (char *)malloc(100);
    handle_error(OUT_OF_MEMORY, "Out of memory");

    return 0;
}