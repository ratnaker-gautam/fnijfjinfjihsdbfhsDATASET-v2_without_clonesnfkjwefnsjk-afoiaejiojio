//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Custom error codes
enum error_codes {
    ERR_NO_ERROR,
    ERR_INVALID_ARGUMENT,
    ERR_MEMORY_ALLOCATION_FAILED,
    ERR_FILE_NOT_FOUND,
    ERR_FILE_READ_FAILED,
    ERR_FILE_WRITE_FAILED,
    ERR_NETWORK_ERROR,
    ERR_UNEXPECTED_ERROR
};

// Custom error handling function
void handle_error(int error_code) {
    switch (error_code) {
        case ERR_NO_ERROR:
            printf("No error occurred.\n");
            break;
        case ERR_INVALID_ARGUMENT:
            printf("Invalid argument passed to function.\n");
            break;
        case ERR_MEMORY_ALLOCATION_FAILED:
            printf("Memory allocation failed.\n");
            break;
        case ERR_FILE_NOT_FOUND:
            printf("File not found.\n");
            break;
        case ERR_FILE_READ_FAILED:
            printf("File read failed.\n");
            break;
        case ERR_FILE_WRITE_FAILED:
            printf("File write failed.\n");
            break;
        case ERR_NETWORK_ERROR:
            printf("Network error occurred.\n");
            break;
        case ERR_UNEXPECTED_ERROR:
            printf("An unexpected error occurred.\n");
            break;
        default:
            printf("Unknown error code: %d\n", error_code);
    }
}

// Function that may throw errors
int divide_numbers(int numerator, int denominator) {
    if (denominator == 0) {
        handle_error(ERR_INVALID_ARGUMENT);
        return -1;
    }
    return numerator / denominator;
}

int main() {
    int result;

    // Attempt to divide two numbers and handle any errors
    result = divide_numbers(10, 5);
    if (result == -1) {
        printf("Error occurred while dividing numbers.\n");
    } else {
        printf("Result of division: %d\n", result);
    }

    // Attempt to divide by zero and handle the error
    result = divide_numbers(10, 0);
    if (result == -1) {
        printf("Error occurred while dividing by zero.\n");
    } else {
        printf("Result of division by zero: %d\n", result);
    }

    return 0;
}