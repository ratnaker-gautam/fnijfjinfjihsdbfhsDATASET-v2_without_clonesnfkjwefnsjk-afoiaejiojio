//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800

void drawPixel(FILE *fp, int x, int y, int color) {
    fprintf(fp, "%d %d %d\n", x % 256, y % 256, color);
}

void drawTriangle(FILE *fp, int x1, int y1, int x2, int y2, int x3, int y3, int color) {
    int x, y;
    for (y = fmin(y1, fmin(y2, y3)); y <= fmax(y1, fmax(y2, y3)); y++) {
        for (x = fmin(x1, fmin(x2, x3)); x <= fmax(x1, fmax(x2, x3)); x++) {
            float area = 0.5 * (-y2 * x3 + x1 * (y3 - y2) + x2 * (y1 - y3) + x3 * (y2 - y1));
            float a = (1/(2*area)) * (y1 * x3 - x1 * y3 + (x3 - x1) * y);
            float b = (1/(2 * area)) * (x1 * y2 - y1 * x2 + (y1 - y2) * x);
            float c = 1 - a - b;

            if (a >= 0 && b >= 0 && c >= 0) {
                drawPixel(fp, x, y, color);
            }
        }
    }
}

void sierpinski(FILE *fp, int x, int y, int size, int depth) {
    int color = 255 - (depth * 20); // Gradual color change
    if (depth == 0) {
        int x1 = x;
        int y1 = y;
        int x2 = x + size;
        int y2 = y;
        int x3 = x + (size / 2);
        int y3 = y + (size * sqrt(3) / 2);
        
        drawTriangle(fp, x1, y1, x2, y2, x3, y3, color);
    } else {
        sierpinski(fp, x, y, size / 2, depth - 1);
        sierpinski(fp, x + size / 2, y, size / 2, depth - 1);
        sierpinski(fp, x + size / 4, y + (size / 2) * sqrt(3) / 2, size / 2, depth - 1);
    }
}

int main() {
    FILE *fp = fopen("sierpinski.ppm", "w");
    if (!fp) {
        fprintf(stderr, "Error: Could not open file for writing.\n");
        return 1;
    }

    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        fprintf(fp, "0 0 0\n"); // Initialize the background to black
    }

    int depth = 6; // Change this to increase/decrease fractal complexity
    sierpinski(fp, 0, 0, WIDTH, depth);

    fclose(fp);
    printf("Fractal image generated: sierpinski.ppm\n");
    return 0;
}