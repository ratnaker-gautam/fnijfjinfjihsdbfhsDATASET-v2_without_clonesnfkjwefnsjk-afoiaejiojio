//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000

int main()
{
    int i, j, x, y;
    double dx, dy, cx, cy;

    dx = dy = 0.01;
    cx = -2.0;
    cy = 0.0;

    for (i = 0; i < N; i++)
    {
        for (j = 0; j < N; j++)
        {
            x = i * dx + cx;
            y = j * dy + cy;

            if (mandelbrot(x, y) == 0)
            {
                printf("%c", 255);
            }
            else
            {
                printf("%c", 0);
            }
        }
        printf("\n");
    }

    return 0;
}

int mandelbrot(double x, double y)
{
    int iter = 0;
    double xx, yy, z, w;

    xx = x;
    yy = y;

    while (iter < 255 && xx * xx + yy * yy < 4)
    {
        w = xx * xx + yy * yy;
        z = 2.0 * xx * yy;
        xx = w - yy + x;
        yy = w + yy + y;
        iter++;
    }

    return iter;
}