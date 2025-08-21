//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function
#include <string.h>

#define MAX_TERMS 20 // Max terms in the Fibonacci sequence
#define DELAY 500000 // Delay in microseconds (500 ms)

// Function to compute Fibonacci numbers
void generate_fibonacci(int terms, long long *fibonacci) {
    fibonacci[0] = 0;
    if (terms > 1) {
        fibonacci[1] = 1;
        for (int i = 2; i < terms; i++) {
            fibonacci[i] = fibonacci[i - 1] + fibonacci[i - 2];
        }
    }
}

// Function to visualize Fibonacci sequence
void visualize_fibonacci(int terms, long long *fibonacci) {
    printf("\nFibonacci Sequence Visualization:\n");

    for (int i = 0; i < terms; i++) {
        // For a better visualization, we print space proportional to value
        long long n = fibonacci[i];

        // Clear line for visualization
        for (int j = 0; j < i; j++) {
            printf("\033[A\033[K"); // Clear line
        }

        printf("Fibonacci term %d: %lld\n", i + 1, n);
        printf("Visualization: ");
        
        // Print stars based on the Fibonacci number
        int bar_length = (int)(n / 100); // scaling down for better visualization
        for (int j = 0; j < bar_length; j++) {
            printf("*");
        }
        
        printf("\n");
        fflush(stdout); // Flush output
        usleep(DELAY); // Sleep for a while for visualization
    }

    printf("\nEnd of Visualization.\n");
    for (int i = 0; i < terms; i++) {
        printf("%lld ", fibonacci[i]);
    }
    printf("\n");
}

int main() {
    int terms = MAX_TERMS;
    long long fibonacci[MAX_TERMS];

    // Generate Fibonacci sequence
    generate_fibonacci(terms, fibonacci);
    
    // Visualize the Fibonacci sequence
    visualize_fibonacci(terms, fibonacci);

    return 0;
}