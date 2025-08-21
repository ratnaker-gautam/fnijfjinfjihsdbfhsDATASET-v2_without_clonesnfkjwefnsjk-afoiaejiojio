//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: artistic
// A brushstroke of colors,
// A canvas of time's embrace,
// Where art meets code,
// In a symphony of grace.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Draw a line, a stroke of genius,
// With hues of computation.
void drawLine(int x1, int y1, int x2, int y2) {
    // Calculate the slope and y-intercept.
    float slope = (float)(y2 - y1) / (x2 - x1);
    float intercept = y1 - slope * x1;

    // Draw the line, pixel by pixel.
    for (int x = x1; x <= x2; x++) {
        int y = (int)(slope * x + intercept);
        // A brushstroke on the canvas,
        // A dot of computation.
        printf(".");
    }
}

// The canvas comes alive with art,
// A masterpiece of time and code.
int main() {
    // Set the stage, the canvas's size.
    int width = 80;
    int height = 25;

    // Measure the time it takes to paint,
// A dance of pixels, a timeless rhyme.
    clock_t start = clock();

    // Draw lines, a symphony of strokes,
    // A dance of computation, a seamless flow.
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            drawLine(i, j, width - i - 1, height - j - 1);
        }
    }

    // The masterpiece complete, a timeless grace,
// A testament to computation's embrace.
    clock_t end = clock();

    // Reveal the time, the art's creation span,
    // A measure of computation's tireless plan.
    printf("\nTime taken: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}