//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    // Initialize the fractal array
    int fractal[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fractal[i][j] = 0;
        }
    }

    // Set the initial parameters
    double cx = -0.7;
    double cy = 0.27015;
    double zoom = 1.0;
    int max_iter = 1000;

    // Iterate over the pixels
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Convert the pixel coordinates to complex coordinates
            double x = (i - WIDTH / 2.0) / (zoom * WIDTH) + cx;
            double y = (j - HEIGHT / 2.0) / (zoom * HEIGHT) + cy;

            // Initialize the complex number
            double zx = x;
            double zy = y;

            // Iterate the complex number
            int iter = 0;
            while (zx * zx + zy * zy < 4 && iter < max_iter) {
                double temp = zx * zx - zy * zy + x;
                zy = 2 * zx * zy + y;
                zx = temp;
                iter++;
            }

            // Set the pixel color based on the number of iterations
            if (iter == max_iter) {
                fractal[i][j] = 0;
            } else {
                fractal[i][j] = iter % 16;
            }
        }
    }

    // Write the fractal to a file
    FILE *file = fopen("fractal.ppm", "wb");
    fprintf(file, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(file, "%d %d %d\n", fractal[i][j], fractal[i][j], fractal[i][j]);
        }
    }
    fclose(file);

    return 0;
}