//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 20
#define FIB_LIMIT 1000

void clearScreen() {
    printf("\033[H\033[J");
}

void drawFibonacciLine(int pos, int length, char character) {
    for (int i = 0; i < pos; i++) {
        printf(" ");
    }
    for (int i = 0; i < length; i++) {
        printf("%c", character);
    }
    printf("\n");
}

void generateFibonacci(int *fib, int n) {
    if (n >= 1) fib[0] = 0;
    if (n >= 2) fib[1] = 1;
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i-1] + fib[i-2];
    }
}

void visualizeFibonacci(int *fib, int n) {
    for (int i = 0; i < n; i++) {
        int length = fib[i] % WIDTH; // Modulo to fit the screen
        char character = '*';
        
        drawFibonacciLine(i, length, character);
        
        usleep(500000); // Pause for a moment to visualize the output
    }
}

int main() {
    int n = 20; // Number of Fibonacci numbers to generate
    int *fib = (int *)malloc(n * sizeof(int));

    if (fib == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    generateFibonacci(fib, n);

    while (1) {
        clearScreen();
        printf("Fibonacci Sequence Visualizer\n");
        printf("--------------------------------\n");
        visualizeFibonacci(fib, n);
    }

    free(fib);
    return EXIT_SUCCESS;
}