//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void printPattern(int n, int row, int col) {
    if (row < n) {
        if (col < n) {
            // Calculate value based on fractal-like behavior
            int value = (int)(pow(2, row) + pow(2, col));
            printf("%2d ", value);
            printPattern(n, row, col + 1); // Move right in the same row
        } else {
            printf("\n");
            printPattern(n, row + 1, 0); // Move to the next row
        }
    }
}

void drawFractal(int n, int size) {
    if (n > 0) {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                // Draw a simple fractal-like pattern
                if (i % 2 == 0 && j % 2 == 0) {
                    printf("* ");
                } else {
                    printf("  ");
                }
            }
            printf("\n");
        }

        // Print a new line for separation
        printf("\n");
        drawFractal(n - 1, size / 2); // Recursive call to draw smaller fractals
    }
}

int main() {
    int n = 5; // Size for the pattern
    int fractalSize = 16; // Base size for fractal drawing

    printf("Generating a unique pattern of numbers based on a fractal-like structure:\n");
    printPattern(n, 0, 0);
    
    printf("\nDrawing a fractal-like pattern:\n");
    drawFractal(3, fractalSize); // Draw a fractal pattern

    return 0;
}