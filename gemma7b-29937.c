//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: immersive
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define WIDTH 1024
#define HEIGHT 1024

int main()
{
    int x, y, i, j;
    double dx, dy, d, r, g, b;
    unsigned char pixel[WIDTH * HEIGHT];

    // Initialize pixel array
    for(i = 0; i < WIDTH * HEIGHT; i++)
    {
        pixel[i] = 0;
    }

    // Set the fractal parameters
    dx = 0.01;
    dy = 0.01;
    d = 2.0;
    r = 0.6;
    g = 0.2;
    b = 0.0;

    // Generate the fractal
    for(x = 0; x < WIDTH; x++)
    {
        for(y = 0; y < HEIGHT; y++)
        {
            int iterations = 0;
            double x_c = (x - WIDTH / 2) * dx;
            double y_c = (y - HEIGHT / 2) * dy;
            double z = 0.0;

            // Iterate over the number of iterations
            while(iterations < d && z < 2.0)
            {
                double x_n = x_c * r + y_c * g + z;
                double y_n = x_c * g + y_c * r + z;
                double z_n = -x_c * x_c - y_c * y_c - z;
                z = sqrt(x_n * x_n + y_n * y_n + z_n * z_n);
                iterations++;
            }

            // Set the pixel color
            pixel[x * HEIGHT + y] = iterations;
        }
    }

    // Display the fractal
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "PPPM\n%d %d\n", WIDTH, HEIGHT);
    for(i = 0; i < WIDTH * HEIGHT; i++)
    {
        fprintf(fp, "%d ", pixel[i]);
    }
    fprintf(fp, "\n");
    fclose(fp);

    return 0;
}