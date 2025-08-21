//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 1024

int main()
{
    int x, y, i, j, n, m, fractal_size = MAX;
    double dx, dy, x_start, y_start, x_end, y_end;

    x_start = -1.5;
    y_start = -1.0;
    x_end = 1.5;
    y_end = 1.0;

    dx = (x_end - x_start) / fractal_size;
    dy = (y_end - y_start) / fractal_size;

    printf("Generating a fractal...\n");

    for (n = 0; n < fractal_size; n++)
    {
        for (m = 0; m < fractal_size; m++)
        {
            x = (int) (x_start + dx * m);
            y = (int) (y_start + dy * n);

            if (Mandelbrot(x, y))
            {
                printf(" ");
            }
            else
            {
                printf(".");
            }
        }

        printf("\n");
    }

    return 0;
}

int Mandelbrot(int x, int y)
{
    int iter_count = 0;
    double c_real = (double) x;
    double c_imag = (double) y;
    double z_real = 0.0;
    double z_imag = 0.0;

    while (iter_count < 255 && z_real * z_real + z_imag * z_imag < 4)
    {
        double z_temp = z_real * z_real + z_imag * z_imag;
        z_real = z_temp + c_real;
        z_imag = 2 * z_imag + c_imag;
        iter_count++;
    }

    if (iter_count == 255)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}