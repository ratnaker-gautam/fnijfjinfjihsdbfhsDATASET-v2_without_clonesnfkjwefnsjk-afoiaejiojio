//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TERMS 100

// Function to calculate the nth Fibonacci number
int fibonacci(int n) {
    if (n <= 1) {
        return n;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Function to print the Fibonacci sequence up to the nth term
void print_fibonacci(int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\n");
}

// Function to plot the Fibonacci sequence using ASCII characters
void plot_fibonacci(int n) {
    // Calculate the maximum height of the plot
    int max_height = (int)ceil(log10(fibonacci(n)));

    // Create a 2D array to store the plot
    char plot[max_height][n];

    // Initialize the plot with spaces
    for (int i = 0; i < max_height; i++) {
        for (int j = 0; j < n; j++) {
            plot[i][j] = ' ';
        }
    }

    // Plot the Fibonacci sequence
    for (int i = 0; i < n; i++) {
        int height = (int)log10(fibonacci(i)) + 1;
        for (int j = 0; j < height; j++) {
            plot[max_height - j - 1][i] = '*';
        }
    }

    // Print the plot
    for (int i = 0; i < max_height; i++) {
        for (int j = 0; j < n; j++) {
            printf("%c", plot[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Print the Fibonacci sequence up to the 100th term
    print_fibonacci(100);

    // Plot the Fibonacci sequence using ASCII characters
    plot_fibonacci(100);

    return 0;
}