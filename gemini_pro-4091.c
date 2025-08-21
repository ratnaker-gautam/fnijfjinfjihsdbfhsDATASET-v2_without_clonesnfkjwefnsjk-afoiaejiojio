//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 256

int main() {
    // Create a 2D array to store the fractal data
    int fractal[WIDTH][HEIGHT];

    // Initialize the fractal data to 0
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fractal[i][j] = 0;
        }
    }

    // Calculate the fractal data
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            double cx = (i - WIDTH / 2) / (WIDTH / 4);
            double cy = (j - HEIGHT / 2) / (HEIGHT / 4);
            double zx = 0;
            double zy = 0;
            int iterations = 0;

            while (zx * zx + zy * zy < 4 && iterations < MAX_ITERATIONS) {
                double temp = zx * zx - zy * zy + cx;
                zy = 2 * zx * zy + cy;
                zx = temp;
                iterations++;
            }

            fractal[i][j] = iterations;
        }
    }

    // Print the fractal data to a file
    FILE *fp = fopen("fractal.txt", "w");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(fp, "%d ", fractal[i][j]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);

    return 0;
}