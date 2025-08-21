//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

#define MAX_VALUE 1000000000

// Function to calculate the nth Fibonacci number
long long fibonacci(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Function to print the Fibonacci sequence up to n terms
void print_fibonacci_sequence(int n) {
    printf("Fibonacci sequence up to %d terms:\n", n);
    for (int i = 0; i < n; i++) {
        printf("%lld ", fibonacci(i));
    }
    printf("\n");
}

// Function to visualize the Fibonacci sequence using ASCII art
void visualize_fibonacci_sequence(int n) {
    printf("Visual representation of the Fibonacci sequence up to %d terms:\n", n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < fibonacci(i); j++) {
            printf("#");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int n = rand() % 100 + 1; // Generate a random number of terms between 1 and 100

    printf("Generating Fibonacci sequence of %d terms...\n", n);
    for (int i = 0; i < n; i++) {
        printf("%lld ", fibonacci(i));
    }
    printf("\n");

    printf("Printing Fibonacci sequence of %d terms...\n", n);
    print_fibonacci_sequence(n);

    printf("Visualizing Fibonacci sequence of %d terms...\n", n);
    visualize_fibonacci_sequence(n);

    return 0;
}