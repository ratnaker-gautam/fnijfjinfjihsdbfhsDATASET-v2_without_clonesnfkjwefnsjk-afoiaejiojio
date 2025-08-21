//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

// Memoization array to store previously computed Fibonacci numbers
long long memo[MAX_SIZE];

// Recursive function to compute Fibonacci numbers with memoization
long long fibonacci(int n) {
    // Check if the value is already computed
    if (n <= 1) {
        return n;
    }
    if (memo[n] != -1) {
        return memo[n];
    }
    // Store the computed value in the memoization array
    memo[n] = fibonacci(n - 1) + fibonacci(n - 2);
    return memo[n];
}

// Function to initialize the memoization array
void initialize_memo() {
    for (int i = 0; i < MAX_SIZE; i++) {
        memo[i] = -1;
    }
}

// Main function to drive the program
int main() {
    int n;

    // Initialize the memoization array
    initialize_memo();

    // User input for Fibonacci series calculation
    printf("Enter a positive integer (up to %d) to compute Fibonacci: ", MAX_SIZE - 1);
    scanf("%d", &n);

    // Input validation
    if (n < 0 || n >= MAX_SIZE) {
        printf("Input must be a non-negative integer less than %d.\n", MAX_SIZE);
        return 1;
    }

    // Compute the nth Fibonacci number
    long long result = fibonacci(n);
    
    // Output the result
    printf("Fibonacci number F(%d) = %lld\n", n, result);
    
    return 0;
}