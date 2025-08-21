//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Mandelbrot set parameters
#define MAX_ITER 1000
#define X_MIN -2.0
#define X_MAX 1.0
#define Y_MIN -1.2
#define Y_MAX 1.2

// Canvas size
#define WIDTH 800
#define HEIGHT 600

// Color palette
static const int palette[] = {
    0x000000, 0x000080, 0x0000FF, 0x008000, 0x00FF00, 0x800000, 0xFF0000, 0xFF00FF,
    0x00FFFF, 0x00FF80, 0x800080, 0xFF0080, 0x808000, 0xFF8000, 0xFF8080, 0x80FF00,
    0x80FFFF, 0xFF80FF, 0xFFFF00, 0xFFFF80, 0x808080, 0xFF8080, 0x80FF80, 0xFF80FF,
    0xFFFFFF
};

int main(void) {
    // Create a canvas
    int canvas[WIDTH][HEIGHT];

    // Iterate over each pixel in the canvas
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            // Calculate the complex number for this pixel
            double cx = X_MIN + (X_MAX - X_MIN) * x / WIDTH;
            double cy = Y_MIN + (Y_MAX - Y_MIN) * y / HEIGHT;

            // Iterate the Mandelbrot set function
            double zx = 0.0;
            double zy = 0.0;
            int iter = 0;
            while (zx * zx + zy * zy < 4.0 && iter < MAX_ITER) {
                double zx_new = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                zx = zx_new;
                iter++;
            }

            // Set the pixel color based on the number of iterations
            canvas[x][y] = palette[iter % (sizeof(palette) / sizeof(palette[0]))];
        }
    }

    // Write the canvas to a PPM file
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(fp, "%d %d %d ", (canvas[x][y] >> 16) & 0xFF, (canvas[x][y] >> 8) & 0xFF, canvas[x][y] & 0xFF);
        }
    }
    fclose(fp);

    return 0;
}