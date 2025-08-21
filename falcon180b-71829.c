//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 256

typedef struct {
    int x, y;
} Vector2;

typedef struct {
    int r, g, b;
} Color;

void drawPixel(int x, int y, Color color) {
    printf("#%02X%02X%02X\n", color.r, color.g, color.b);
}

Color getColor(int iterations) {
    int red = iterations % COLOR_COUNT;
    int green = (iterations / COLOR_COUNT) % COLOR_COUNT;
    int blue = (iterations / (COLOR_COUNT * COLOR_COUNT)) % COLOR_COUNT;

    return (Color) { red, green, blue };
}

int mandelbrotIterations(Vector2 point, int maxIterations) {
    Vector2 z = { 0, 0 };
    int iterations = 0;

    while (iterations < maxIterations && z.x * z.x + z.y * z.y < 4) {
        z.x = z.x * z.x - z.y * z.y + point.x;
        z.y = 2 * z.x * z.y + point.y;
        iterations++;
    }

    return iterations;
}

void generateFractal(int xStart, int yStart, int xEnd, int yEnd) {
    printf("<svg xmlns='http://www.w3.org/2000/svg' version='1.1' width='%d' height='%d'>\n", WIDTH, HEIGHT);

    for (int y = yStart; y < yEnd; y++) {
        for (int x = xStart; x < xEnd; x++) {
            Vector2 point = { (double)x / WIDTH * 3 - 2, (double)y / HEIGHT * 2 - 1 };
            int iterations = mandelbrotIterations(point, MAX_ITERATIONS);

            Color color = getColor(iterations);
            drawPixel(x, y, color);
        }
    }

    printf("</svg>\n");
}

int main() {
    srand(time(NULL));

    generateFractal(0, 0, WIDTH, HEIGHT);

    return 0;
}