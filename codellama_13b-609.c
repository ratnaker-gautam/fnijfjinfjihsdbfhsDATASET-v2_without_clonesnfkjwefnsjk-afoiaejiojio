//Code Llama-13B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: brave
/*
 * Fibonacci Sequence Visualizer
 * by Brave
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Global variables
int n, a, b, c;

// Function to calculate Fibonacci sequence
int fib(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fib(n-1) + fib(n-2);
    }
}

// Function to generate random color
void rand_color() {
    int r, g, b;
    r = rand() % 255 + 1;
    g = rand() % 255 + 1;
    b = rand() % 255 + 1;
    printf("%d,%d,%d", r, g, b);
}

int main() {
    // Initialize variables
    n = 10;
    a = 0;
    b = 1;
    c = 1;

    // Generate Fibonacci sequence
    for (int i = 0; i < n; i++) {
        printf("%d, ", c);
        a = b;
        b = c;
        c = a + b;
    }

    // Generate random colors for each number
    for (int i = 0; i < n; i++) {
        rand_color();
        printf("\n");
    }

    return 0;
}