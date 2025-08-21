//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 2000

int main()
{
    int i, j, x, y, z, iteration = 0;
    double r, g, b, c, d, e, f, x1, y1, x2, y2, r1, r2, g1, g2, b1, b2;

    system("clear");

    x = MAX;
    y = MAX;

    for (i = 0; i < x; i++)
    {
        for (j = 0; j < y; j++)
        {
            iteration = 0;

            r = (double)i / x;
            g = (double)j / y;

            x1 = -2.0 + 4.0 * r;
            y1 = -1.0 + 2.0 * g;

            x2 = x1 + 0.01;
            y2 = y1 + 0.01;

            r1 = x2 - x1;
            g1 = y2 - y1;

            r2 = x1 - x2;
            g2 = y1 - y2;

            b1 = sqrt(r1 * r1 + g1 * g1);
            b2 = sqrt(r2 * r2 + g2 * g2);

            if (b1 < b2)
            {
                iteration++;
            }

            printf("%d ", iteration);
        }
        printf("\n");
    }

    return 0;
}