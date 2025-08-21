//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_INPUT_LEN 1024
#define MAX_ERROR_MSG_LEN 256

typedef enum {
    SUCCESS,
    INVALID_INPUT,
    OUT_OF_BOUNDS,
    DIVIDE_BY_ZERO,
    MEMORY_ALLOCATION_FAILED
} error_t;

void handle_error(error_t error, const char* func, const char* file, int line) {
    if (error == INVALID_INPUT) {
        fprintf(stderr, "Invalid input: %s\n", func);
    } else if (error == OUT_OF_BOUNDS) {
        fprintf(stderr, "Out of bounds: %s\n", func);
    } else if (error == DIVIDE_BY_ZERO) {
        fprintf(stderr, "Divide by zero: %s\n", func);
    } else if (error == MEMORY_ALLOCATION_FAILED) {
        fprintf(stderr, "Memory allocation failed: %s\n", func);
    } else {
        fprintf(stderr, "Unknown error: %d\n", error);
    }
    exit(1);
}

int main() {
    int x = 5;
    int y = 0;

    // Test for divide by zero
    if (y / x == 0) {
        handle_error(DIVIDE_BY_ZERO, __func__, __FILE__, __LINE__);
    }

    // Test for out of bounds
    if (x > 10) {
        handle_error(OUT_OF_BOUNDS, __func__, __FILE__, __LINE__);
    }

    // Test for invalid input
    char str[MAX_INPUT_LEN];
    if (fgets(str, MAX_INPUT_LEN, stdin) == NULL) {
        handle_error(INVALID_INPUT, __func__, __FILE__, __LINE__);
    }

    // Test for memory allocation failure
    char* p = malloc(1);
    if (p == NULL) {
        handle_error(MEMORY_ALLOCATION_FAILED, __func__, __FILE__, __LINE__);
    }

    free(p);

    return 0;
}