//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int x, y, i, n, m;
    double dx, dy, d, cx, cy, cr, r, angle, real, imag;
    FILE *fp;

    fp = fopen("fractal.txt", "w");

    n = 1000;
    m = 1000;
    dx = 2.0 / n;
    dy = 2.0 / m;
    d = 0.5;
    cx = -1.0;
    cy = 0.0;
    cr = 0.0;
    r = 1.0;
    angle = 0.0;
    real = 0.0;
    imag = 0.0;

    for (x = 0; x < n; x++)
    {
        for (y = 0; y < m; y++)
        {
            for (i = 0; i < 10; i++)
            {
                angle = (i * 2 * M_PI) / 10;
                real = cx + dx * x + d * cos(angle);
                imag = cy + dy * y + d * sin(angle);
                if (real * real + imag * imag <= r)
                {
                    fprintf(fp, "%c", 255);
                }
                else
                {
                    fprintf(fp, "%c", 0);
                }
            }
        }
    }

    fclose(fp);

    return 0;
}