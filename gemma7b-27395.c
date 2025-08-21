//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int x, y, z;
    double dx, dy, dz, r, g, b, i, j, k;

    system("clear");

    r = 2.0;
    g = 1.0;
    b = 0.0;

    dx = 0.01;
    dy = 0.01;
    dz = 0.01;

    i = -r;
    j = -r;
    k = 0.0;

    for (x = 0; x < 1000; x++)
    {
        for (y = 0; y < 1000; y++)
        {
            for (z = 0; z < 1000; z++)
            {
                i = -r + dx * x;
                j = -r + dy * y;
                k = 0.0 + dz * z;

                if (mandelbrot(i, j, k) == 0)
                {
                    printf("%c", 240);
                }
                else
                {
                    printf("%c", 0);
                }
            }
            printf("\n");
        }
    }

    return 0;
}

int mandelbrot(double x, double y, double z)
{
    int iter = 0;

    for (iter = 0; iter < 255 && (x * x + y * y) < 4.0; iter++)
    {
        double w = x * x + y * y;
        double h = 2.0 * x * y;
        x = w - h * h + z;
        y = h * w + z;
    }

    if (iter == 255)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}