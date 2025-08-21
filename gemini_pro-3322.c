//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} point;

int main() {
    int fib[WIDTH];
    int i, j, k, l;
    point p[WIDTH * HEIGHT];
    char screen[WIDTH * HEIGHT];

    // Initialize screen with spaces
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        screen[i] = ' ';
    }

    // Calculate Fibonacci sequence
    fib[0] = 0;
    fib[1] = 1;
    for (i = 2; i < WIDTH; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }

    // Generate points
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            p[i * HEIGHT + j].x = i;
            p[i * HEIGHT + j].y = j;
        }
    }

    // Draw Fibonacci sequence
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < fib[i]; j++) {
            screen[p[i * HEIGHT + j].x * HEIGHT + p[i * HEIGHT + j].y] = '*';
        }
    }

    // Print screen
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", screen[j * HEIGHT + i]);
        }
        printf("\n");
    }

    return 0;
}