//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// Error handling module
void handle_error(const char* message) {
    printf("Error: %s\n", message);
    if (message[0] == 'E') {
        // Exit the program with a non-zero status
        exit(1);
    } else {
        // Print the error message and continue executing
        printf("Error: %s\n", message);
    }
}

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

int main() {
    int result;
    char message[100];

    // Test case 1: Valid input
    result = factorial(5);
    if (result == 120) {
        printf("Test case 1 passed\n");
    } else {
        sprintf(message, "Expected result: 120, Actual result: %d", result);
        handle_error(message);
    }

    // Test case 2: Invalid input (negative number)
    result = factorial(-1);
    if (result == -1) {
        printf("Test case 2 passed\n");
    } else {
        sprintf(message, "Expected result: -1, Actual result: %d", result);
        handle_error(message);
    }

    // Test case 3: Divide by zero
    result = factorial(0);
    if (result == 1) {
        printf("Test case 3 passed\n");
    } else {
        sprintf(message, "Expected result: 1, Actual result: %d", result);
        handle_error(message);
    }

    return 0;
}