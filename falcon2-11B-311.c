//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: satisfied
#include <stdio.h>
#include <math.h>

#define DIM 1024

int main(void) {
    double mandelbrot_point[DIM][DIM];
    int i, j, k;

    // Initialize mandelbrot_point to all zeros
    for (i = 0; i < DIM; i++) {
        for (j = 0; j < DIM; j++) {
            mandelbrot_point[i][j] = 0;
        }
    }

    // Set the starting point of the iteration
    double cx = -0.5;
    double cy = 0.0;
    double zx = 0.0;
    double zy = 0.0;

    // Iterate through each pixel in the image
    for (i = 0; i < DIM; i++) {
        for (j = 0; j < DIM; j++) {
            // Calculate the complex number for the current pixel
            zx = cx + (double) i / DIM;
            zy = cy + (double) j / DIM;

            // Iterate the complex number to see if it escapes to infinity
            for (k = 0; k < 100; k++) {
                double temp = zx * zx - zy * zy + cx;
                zx = zy * zy - zx * zx + cy;
                zy = temp;
                if (zx * zx + zy * zy > 4.0) {
                    mandelbrot_point[i][j] = k;
                    break;
                }
            }
        }
    }

    // Display the mandelbrot set
    for (i = 0; i < DIM; i++) {
        for (j = 0; j < DIM; j++) {
            printf("%d ", mandelbrot_point[i][j]);
        }
        printf("\n");
    }

    return 0;
}