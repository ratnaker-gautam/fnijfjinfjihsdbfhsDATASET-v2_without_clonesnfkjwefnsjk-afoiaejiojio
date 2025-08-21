//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function

#define MAX_TERMS 20 // Maximum number of Fibonacci terms
#define SPACE 4      // Space between the numbers in the visualization

void printFibonacci(int n) {
    long long fib[n];

    // First two Fibonacci numbers
    fib[0] = 0;
    fib[1] = 1;

    // Calculate Fibonacci sequence
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i-1] + fib[i-2];
    }

    // Visualize the Fibonacci sequence in a peaceful manner
    printf("\n\n~~~ Peaceful Fibonacci Sequence Visualization ~~~\n");
    printf("---------------------------------------------------\n");
    
    for (int i = 0; i < n; i++) {
        // Print the Fibonacci term
        printf("%*lld", SPACE, fib[i]);

        // Create a simple visual representation
        for (long long j = 0; j < fib[i] / 10; j++) { // Scale down for visualization
            printf("=");
        }
        printf("\n");

        // Sleep to create a peaceful effect
        sleep(1);
    }

    printf("\n---------------------------------------------------\n");
    printf("~~~ Embrace the beauty of the Fibonacci sequence! ~~~\n");
}

int main() {
    // Welcome message
    printf("Welcome to the Fibonacci Sequence Visualizer!\n");
    printf("This program beautifully displays the first %d terms of the Fibonacci sequence.\n", MAX_TERMS);

    // Start the visualization
    printFibonacci(MAX_TERMS);

    return 0;
}