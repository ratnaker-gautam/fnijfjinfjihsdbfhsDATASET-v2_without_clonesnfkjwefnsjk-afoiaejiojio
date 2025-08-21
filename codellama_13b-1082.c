//Code Llama-13B DATASET v1.0 Category: Error handling ; Style: modular
// Error handling example program in a modular style

#include <stdio.h>
#include <stdlib.h>

// Error codes
#define E_SUCCESS 0
#define E_INVALID_ARGS 1
#define E_OUT_OF_MEMORY 2

// Function to print an error message
void print_error(int err_code, char *msg) {
    switch (err_code) {
        case E_SUCCESS:
            printf("Success!\n");
            break;
        case E_INVALID_ARGS:
            printf("Invalid arguments: %s\n", msg);
            break;
        case E_OUT_OF_MEMORY:
            printf("Out of memory: %s\n", msg);
            break;
        default:
            printf("Unknown error: %d\n", err_code);
            break;
    }
}

// Function to allocate memory
void *allocate_memory(size_t size) {
    void *ptr = malloc(size);
    if (!ptr) {
        print_error(E_OUT_OF_MEMORY, "Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

// Function to perform some operation
void perform_operation(int x, int y) {
    if (x < 0 || y < 0) {
        print_error(E_INVALID_ARGS, "Invalid arguments");
        exit(EXIT_FAILURE);
    }
    // Perform some operation
}

int main() {
    // Allocate memory
    int *ptr = allocate_memory(sizeof(int));

    // Perform operation
    perform_operation(10, 5);

    // Free memory
    free(ptr);

    return 0;
}