//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MAX_ITERATIONS 1000

int main()
{
    int width = 800;
    int height = 600;
    int max_x = 2.0 * width / 2;
    int max_y = 2.0 * height / 2;
    int iterations;

    FILE *fp = fopen("mandelbrot.ppm", "w");
    fprintf(fp, "P6\n%d %d\n255\n", width, height); // Output file format

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            double x_real = (double)x / (double)width - 1;
            double x_imag = (double)(width - x) / (double)width - 1;
            double y_real = (double)y / (double)height - 1;
            double y_imag = (double)(height - y) / (double)height - 1;

            iterations = 0;
            double z_real = x_real;
            double z_imag = x_imag;

            while (z_real * z_real + z_imag * z_imag <= 4 && iterations < MAX_ITERATIONS)
            {
                z_real = z_real * z_real - z_imag * z_imag + x_real;
                z_imag = 2 * z_real * z_imag + x_imag;
                iterations++;
            }

            int color_index = 0;
            if (iterations == MAX_ITERATIONS)
                color_index = 0;
            else if (iterations == 1)
                color_index = 255;
            else if (iterations == 2)
                color_index = 255;
            else if (iterations == 3)
                color_index = 255;
            else
                color_index = 0;

            fprintf(fp, "%d %d %d\n", (color_index << 16) | (color_index << 8) | color_index, 255, 255);
        }
    }

    fclose(fp);

    return 0;
}