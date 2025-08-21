//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double x, y;
} point;

point points[WIDTH * HEIGHT];

void draw_fractal(int width, int height, double x, double y, double scale) {
    if (width <= 1 || height <= 1) {
        return;
    }

    double half_width = width / 2;
    double half_height = height / 2;

    // Draw the top left quadrant
    draw_fractal(half_width, half_height, x, y, scale);

    // Draw the top right quadrant
    draw_fractal(half_width, half_height, x + half_width, y, scale);

    // Draw the bottom left quadrant
    draw_fractal(half_width, half_height, x, y + half_height, scale);

    // Draw the bottom right quadrant
    draw_fractal(half_width, half_height, x + half_width, y + half_height, scale);

    // Now, draw the "sides" of the fractal
    int i, j;
    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            if (i == 0 || j == 0 || i == width - 1 || j == height - 1) {
                points[i + j * width].x = x + i * scale;
                points[i + j * width].y = y + j * scale;
            }
        }
    }
}

int main() {
    draw_fractal(WIDTH, HEIGHT, -2.0, -1.5, 0.005);

    // Now, write the points to a file
    FILE *fp = fopen("fractal.txt", "w");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    int i;
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        fprintf(fp, "%f %f\n", points[i].x, points[i].y);
    }

    fclose(fp);

    return EXIT_SUCCESS;
}