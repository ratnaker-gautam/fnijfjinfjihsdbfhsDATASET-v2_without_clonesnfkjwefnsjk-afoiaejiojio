//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 100
#define SCALE 2

int main(void) {
    double x = 0;
    double y = 0;
    int iterations = 0;

    // Initialize fractal with origin
    printf("Initializing with origin: (0, 0)\n");
    x = 0;
    y = 0;

    // Set number of iterations
    printf("Setting number of iterations to %d\n", MAX_ITERATIONS);

    // Set scaling factor
    printf("Setting scaling factor to %f\n", SCALE);

    // Iterate through iterations
    while (iterations < MAX_ITERATIONS) {
        // Move to new position
        x += cos(x * 0.3) * 0.1;
        y += sin(y * 0.3) * 0.1;

        // Check if out of bounds
        if (x < -1 || x > 1 || y < -1 || y > 1) {
            printf("Out of bounds. Iterations: %d\n", iterations);
            break;
        }

        // Increase iteration count
        iterations++;
    }

    // Draw fractal
    printf("Drawing fractal...\n");

    // Calculate scaling factor
    double scale = pow(SCALE, iterations);

    // Calculate size of image
    int width = 2 * scale * 100;
    int height = 2 * scale * 100;

    // Allocate memory for image
    double *image = malloc(width * height * sizeof(double));

    // Calculate pixel positions
    int x_pos = 0;
    int y_pos = 0;

    // Set pixel values
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Calculate pixel color
            double color = (x - x_pos) / width + (y - y_pos) / height;
            double intensity = (1 - abs(color - 0.5)) * 0.5;
            double hue = (color - 0.5) / 0.5;

            // Set pixel color
            image[y * width + x] = intensity * hue;
        }

        y_pos += scale;
        x_pos += scale;
    }

    // Free memory
    free(image);

    // Display fractal
    printf("Fractal generated:\n");

    // Display image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf(" ");
            if (image[y * width + x] > 0.5)
                printf("#");
            else
                printf(" ");
        }
        printf("\n");
    }

    return 0;
}