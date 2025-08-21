//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_TERMS 20
#define WIDTH 50

void print_fibonacci(int terms) {
    long long fib[MAX_TERMS];
    fib[0] = 0;
    fib[1] = 1;

    for (int i = 2; i < terms; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }

    printf("Fibonacci Sequence:\n");
    for (int i = 0; i < terms; i++) {
        printf("%lld ", fib[i]);
    }
    printf("\n");
    
    visualize_fibonacci(fib, terms);
}

void visualize_fibonacci(long long *fib, int terms) {
    printf("\nVisualization of Fibonacci Sequence:\n");
    for (int i = 0; i < terms; i++) {
        long long scaled_value = (fib[i] * WIDTH) / fib[terms - 1];  // Scale to fit the width
        printf("%2d: ", i);
        for (long long j = 0; j < scaled_value; j++) {
            printf("=");
        }
        printf(" (%lld)\n", fib[i]);
        usleep(300000); // Sleep for 300 milliseconds to create a visual effect
    }
}

int main() {
    int terms;
    
    printf("Enter the number of terms in the Fibonacci sequence (up to %d): ", MAX_TERMS);
    scanf("%d", &terms);

    if (terms < 1 || terms > MAX_TERMS) {
        fprintf(stderr, "Invalid input. Please enter a number between 1 and %d.\n", MAX_TERMS);
        return EXIT_FAILURE;
    }

    print_fibonacci(terms);

    return EXIT_SUCCESS;
}