//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_TERMS 50
#define DELAY 500000 // Microseconds between each term display

// Function to generate Fibonacci numbers
void generate_fibonacci(long long int *fib, int n) {
    fib[0] = 0;
    fib[1] = 1;
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }
}

// Function to visualize Fibonacci numbers
void visualize_fibonacci(long long int *fib, int n) {
    printf("\033[1;32m"); // Set text color to green
    for (int i = 0; i < n; i++) {
        printf("\033[1;34mTerm %d: %lld\n", i + 1, fib[i]); // Set text color to blue
        printf("\033[0m"); // Reset text color
        
        // Visualization in console using ASCII art
        for (long long int j = 0; j < fib[i] / 10000000; j++) {
            printf("█"); // Print a block for each chunk
        }
        
        printf(" (Value: %lld)\n", fib[i]);
        
        // Introduce delay for better visualization
        usleep(DELAY);
    }
    printf("\033[0m"); // Reset text color
}

int main() {
    long long int fibonacci[MAX_TERMS];
    
    printf("\033[1;33m"); // Set text color to yellow
    printf("---- Welcome to the Fibonacci Sequence Visualizer ----\n");
    printf("This futuristic program generates and visualizes the first %d Fibonacci terms in style.\n", MAX_TERMS);
    printf("-----------------------------------------------------\n");
    printf("\033[0m"); // Reset text color

    generate_fibonacci(fibonacci, MAX_TERMS);
    visualize_fibonacci(fibonacci, MAX_TERMS);

    printf("\033[1;37m"); // Set text color to white
    printf("---- Thank you for using the Fibonacci Visualizer! ----\n");
    printf("Explore more Fibonacci numbers and dive into the mysteries of mathematics.\n");
    printf("-----------------------------------------------------\n");
    printf("\033[0m"); // Reset text color
    
    return 0;
}