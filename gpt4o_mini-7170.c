//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_TERMS 20
#define ASCII_HEIGHT 20
#define SCALE_FACTOR 2

void generate_fibonacci(int *fib, int n);
void display_fibonacci(int *fib, int n);
void display_visualization(int *fib, int n);

int main() {
    int fibonacci[MAX_TERMS];

    printf("Fibonacci Sequence Visualizer\n");
    printf("Generating the first %d terms...\n\n", MAX_TERMS);

    // Generate the Fibonacci sequence
    generate_fibonacci(fibonacci, MAX_TERMS);

    // Display the Fibonacci numbers
    display_fibonacci(fibonacci, MAX_TERMS);

    // Display visualization of the Fibonacci sequence
    display_visualization(fibonacci, MAX_TERMS);

    return 0;
}

// Function to generate Fibonacci numbers
void generate_fibonacci(int *fib, int n) {
    fib[0] = 0;
    fib[1] = 1;

    for (int i = 2; i < n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }
}

// Function to display the Fibonacci numbers
void display_fibonacci(int *fib, int n) {
    printf("The Fibonacci sequence:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", fib[i]);
    }
    printf("\n\n");
}

// Function to visualize the growth of the Fibonacci sequence
void display_visualization(int *fib, int n) {
    printf("Visualizing the Fibonacci Sequence:\n");

    for (int i = 0; i < n; i++) {
        int height = fib[i] / SCALE_FACTOR;

        // Limit the height to ASCII_HEIGHT
        if (height > ASCII_HEIGHT) {
            height = ASCII_HEIGHT;
        }

        // Display the number of stars equal to the Fibonacci number
        for (int j = 0; j < height; j++) {
            printf("*");
        }
        printf(" | Fibonacci(%d) = %d\n", i, fib[i]);

        // Sleep for a brief moment for better visualization
        usleep(500000); // Pause for 0.5 seconds
    }
    printf("\nVisualization Complete!\n");
}