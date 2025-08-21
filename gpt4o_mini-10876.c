//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define MAX_TERMS 20 // Limiting to the first 20 Fibonacci numbers
#define DELAY 500000 // Delay in microseconds for visualization

// Function prototypes
void compute_fibonacci(int terms, unsigned long long *fib);
void visualize_fibonacci(int terms, unsigned long long *fib);
void display_fibonacci(int n, unsigned long long *fib);

int main() {
    unsigned long long fib[MAX_TERMS];

    // Compute Fibonacci sequence
    compute_fibonacci(MAX_TERMS, fib);

    // Visualize Fibonacci sequence
    visualize_fibonacci(MAX_TERMS, fib);

    return 0;
}

// Function to compute Fibonacci numbers
void compute_fibonacci(int terms, unsigned long long *fib) {
    if (terms < 1) return;

    fib[0] = 0;
    if (terms > 1) {
        fib[1] = 1;
    }

    for (int i = 2; i < terms; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }
}

// Function to visualize the Fibonacci sequence
void visualize_fibonacci(int terms, unsigned long long *fib) {
    printf("Visualizing the first %d terms of the Fibonacci sequence:\n", terms);
    for (int i = 0; i < terms; i++) {
        display_fibonacci(i + 1, fib);
        usleep(DELAY); // Create a delay for better visualization
    }
}

// Function to display Fibonacci numbers
void display_fibonacci(int n, unsigned long long *fib) {
    for (int i = 0; i < n; i++) {
        // Formatting the output
        printf("%llu\t", fib[i]);
    }
    printf("\n");
}