//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

// Function to calculate the nth Fibonacci number using recursion
unsigned long long fibonacci(int n) {
    // Base cases
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }
    
    // Recursive calls
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Function to print the Fibonacci series up to n terms
void print_fibonacci_series(int terms) {
    printf("Fibonacci series up to %d terms:\n", terms);
    for (int i = 0; i < terms; i++) {
        printf("%llu ", fibonacci(i));
    }
    printf("\n");
}

// Function to handle user input and validate it
int get_user_input() {
    char buffer[100];
    int num;

    // Prompt the user for input
    printf("Enter the number of Fibonacci terms you want to display: ");
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        // Convert user input to an integer
        char *endptr;
        num = strtol(buffer, &endptr, 10);

        // Check for conversion errors
        if (endptr == buffer || *endptr != '\n' || num < 0) {
            fprintf(stderr, "Invalid input. Please enter a non-negative integer.\n");
            return -1; // Return an error code
        }
        
        return num; // Return the valid input
    }
    
    fprintf(stderr, "Error reading input.\n");
    return -1; // Return error code for fgets failure
}

// Main function
int main() {
    int terms;

    // Get user input
    terms = get_user_input();
    if (terms < 0) {
        return EXIT_FAILURE; // Exit on invalid input
    }

    // Print the Fibonacci series
    print_fibonacci_series(terms);

    return EXIT_SUCCESS; // Exit successfully
}