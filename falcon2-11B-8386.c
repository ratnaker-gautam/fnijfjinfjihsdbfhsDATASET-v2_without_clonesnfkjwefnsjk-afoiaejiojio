//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: Alan Turing
#include <stdio.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define PRECISION 1000

int main() {
    // Initialize the variables
    int x = 0;
    int y = 0;
    int iterations = 0;

    // Generate the Mandelbrot set
    while (iterations < MAX_ITERATIONS) {
        double zx = 0;
        double zy = 0;
        double cx = 0;
        double cy = 0;
        double r = 0;
        double g = 0;
        double b = 0;

        // Calculate the coordinates
        cx = (double)x / PRECISION;
        cy = (double)y / PRECISION;

        // Calculate the complex number
        zx = cx * cx - cy * cy;
        zy = 2 * cx * cy;

        // Perform the iterations
        for (int i = 0; i < PRECISION; i++) {
            r += 0.5;
            g += zx;
            b += zy;

            // Check if the complex number becomes too large
            if (r > 2 || g > 2 || b > 2) {
                iterations = i;
                break;
            }

            zx = g * g - r * r;
            zy = 2 * g * r;
        }

        // Output the color value
        printf("%d %d %d\n", iterations, 255, iterations * 255);

        // Move to the next point in the set
        x += 1;
        y += 1;
        iterations = 0;
    }

    return 0;
}