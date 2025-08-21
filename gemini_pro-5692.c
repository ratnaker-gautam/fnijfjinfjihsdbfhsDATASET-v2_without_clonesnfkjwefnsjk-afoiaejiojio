//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_FIB 40

int main() {
    // Initialize the Fibonacci sequence
    int fib[MAX_FIB];
    fib[0] = 0;
    fib[1] = 1;
    for (int i = 2; i < MAX_FIB; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }

    // Initialize the screen
    char screen[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    // Draw the Fibonacci sequence
    int x = 0;
    int y = 0;
    for (int i = 0; i < MAX_FIB; i++) {
        // Calculate the height of the bar
        int height = (int) (fib[i] * (HEIGHT - 2) / (double) fib[MAX_FIB - 1]);

        // Draw the bar
        for (int j = 0; j < height; j++) {
            screen[y + j][x] = '|';
        }

        // Increment the x coordinate
        x++;

        // If the x coordinate reaches the end of the screen, wrap around to the beginning
        if (x == WIDTH) {
            x = 0;
            y++;
        }
    }

    // Print the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", screen[i][j]);
        }
        printf("\n");
    }

    return 0;
}