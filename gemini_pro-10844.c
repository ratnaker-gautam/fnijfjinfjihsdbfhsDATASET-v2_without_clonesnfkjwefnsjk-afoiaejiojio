//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define CANVAS_WIDTH 160
#define CANVAS_HEIGHT 64

static unsigned char canvas[CANVAS_HEIGHT][CANVAS_WIDTH];

void clearCanvas() {
    for (int y = 0; y < CANVAS_HEIGHT; y++) {
        for (int x = 0; x < CANVAS_WIDTH; x++) {
            canvas[y][x] = 0;
        }
    }
}

void drawPixel(int x, int y) {
    if (x >= 0 && x < CANVAS_WIDTH && y >= 0 && y < CANVAS_HEIGHT) {
        canvas[y][x] = 1;
    }
}

void drawLine(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (x0 != x1 || y0 != y1) {
        drawPixel(x0, y0);
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

int main() {
    int n = 0, a = 1, b = 1;

    while (1) {
        // Calculate the next Fibonacci number
        int c = a + b;

        // Draw the Fibonacci spiral
        drawLine(n, c, n, 0);

        // Update the Fibonacci numbers
        a = b;
        b = c;

        // Update the canvas
        clearCanvas();
        for (int y = 0; y < CANVAS_HEIGHT; y++) {
            for (int x = 0; x < CANVAS_WIDTH; x++) {
                if (canvas[y][x]) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Sleep for a short time
        usleep(100000);

        // Increment the Fibonacci number index
        n++;
    }

    return 0;
}