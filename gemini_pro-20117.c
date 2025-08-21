//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

int main()
{
    // Create a file to store the fractal image
    FILE *fp = fopen("fractal.ppm", "w");
    if (fp == NULL)
    {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Write the header information to the file
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Initialize the complex plane
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;

    // Iterate over each pixel in the image
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            // Convert the pixel coordinates to complex coordinates
            double cx = xmin + (xmax - xmin) * x / WIDTH;
            double cy = ymin + (ymax - ymin) * y / HEIGHT;

            // Initialize the complex number z
            double complex z = 0.0 + 0.0 * I;

            // Iterate the complex number z through the Mandelbrot set formula
            int iterations = 0;
            while (cabs(z) < 2.0 && iterations < 1000)
            {
                z = z * z + cx + cy * I;
                iterations++;
            }

            // Convert the number of iterations to a color value
            int color = 255 * (1.0 - iterations / 1000.0);

            // Write the color value to the file
            fprintf(fp, "%d %d %d ", color, color, color);
        }
    }

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}