//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: random
#include <stdio.h>
#include <stdlib.h>

// Custom structure for error handling
typedef struct {
    int code;
    const char* message;
} Error;

// Function to handle errors
void handle_error(Error err) {
    switch (err.code) {
        case 1:
            fprintf(stderr, "Error %d: %s\n", err.code, err.message);
            break;
        case 2:
            fprintf(stderr, "Warning %d: %s\n", err.code, err.message);
            break;
        default:
            fprintf(stderr, "Unknown Error: %s\n", err.message);
            break;
    }
}

// Function that could fail
int divide(int a, int b, Error* err) {
    if (b == 0) {
        err->code = 1;
        err->message = "Division by zero is not allowed";
        return 0; // return zero on error
    }
    return a / b;
}

// Function to allocate memory
int* allocate_memory(size_t size, Error* err) {
    int* ptr = (int*)malloc(size * sizeof(int));
    if (ptr == NULL) {
        err->code = 1;
        err->message = "Memory allocation failed";
        return NULL; // return NULL on error
    }
    return ptr;
}

// Main program demonstrating error handling
int main() {
    Error err;
    err.code = 0;
    err.message = "";

    // Test division
    int num1 = 10;
    int num2 = 0; // Change this to a non-zero value to avoid error
    int result = divide(num1, num2, &err);
    if (err.code != 0) {
        handle_error(err);
    } else {
        printf("Division Result: %d\n", result);
    }

    // Test memory allocation
    size_t array_size = 5;
    int* array = allocate_memory(array_size, &err);
    if (err.code != 0) {
        handle_error(err);
    } else {
        // Initialize and print array
        for (size_t i = 0; i < array_size; i++) {
            array[i] = (int)(i * 2); // Simple initialization
        }

        printf("Allocated array: ");
        for (size_t i = 0; i < array_size; i++) {
            printf("%d ", array[i]);
        }
        printf("\n");
    }
    
    // Simulate some errors from user input
    int user_input = -1; // Assume user mistakenly enters -1
    if (user_input < 0) {
        err.code = 2;
        err.message = "User input cannot be negative";
        handle_error(err);
    }

    // Cleanup
    if (array != NULL) {
        free(array);
        printf("Memory freed successfully.\n");
    }

    return 0;
}