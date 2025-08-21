//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: real-life
#include <stdio.h>
#include <math.h>

int main()
{
    int x, y, i, j, r, g, b;
    double zx, zy, zoom, x0, y0;

    x0 = -1.5;
    y0 = -1.0;
    zoom = 2.0;
    r = 255;
    g = 255;
    b = 255;

    printf("Press any key to start...\n");
    getchar();

    for (i = 0; i < 1000; i++)
    {
        for (j = 0; j < 1000; j++)
        {
            zx = x0 + zoom * (double)j / 1000.0;
            zy = y0 + zoom * (double)i / 1000.0;

            if (Mandelbrot(zx, zy) == 0)
            {
                printf("(%d, %d) ", r, g);
            }
            else
            {
                printf("(%d, %d) ", b, b);
            }
        }
        printf("\n");
    }

    return 0;
}

int Mandelbrot(double x, double y)
{
    int i, iter;
    double z, w, c_re, c_im;

    c_re = x;
    c_im = y;
    z = 0.0;
    w = 0.0;
    iter = 0;

    for (i = 0; z < 2 && iter < 255; i++)
    {
        w = z * z + c_re * z + c_im * c_im;
        z = w * w + c_re * w + c_im * c_im;
        iter++;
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