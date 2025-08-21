//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

int main()
{
    // Create the image
    int image[WIDTH][HEIGHT];

    // Initialize the image to black
    for (int x = 0; x < WIDTH; x++)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            image[x][y] = 0;
        }
    }

    // Define the fractal parameters
    double cx = -0.7;
    double cy = 0.27015;
    double zoom = 1.0;
    int max_iterations = 256;

    // Iterate over each pixel in the image
    for (int x = 0; x < WIDTH; x++)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            // Convert pixel coordinates to complex coordinates
            double zx = ((4.0 * x / WIDTH) - 2.0) * zoom + cx;
            double zy = ((2.0 * y / HEIGHT) - 1.0) * zoom + cy;

            // Iterate the pixel through the fractal function
            int iterations = 0;
            while (iterations < max_iterations && zx * zx + zy * zy < 4.0)
            {
                double temp = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                zx = temp;
                iterations++;
            }

            // Set the pixel color based on the number of iterations
            if (iterations == max_iterations)
            {
                image[x][y] = 0;
            }
            else
            {
                image[x][y] = (255 * iterations) / max_iterations;
            }
        }
    }

    // Write the image to a file
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            fprintf(fp, "%d %d %d\n", image[x][y], image[x][y], image[x][y]);
        }
    }
    fclose(fp);

    return 0;
}