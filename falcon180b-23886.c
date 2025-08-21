//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: retro
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846
#define MAX_ITERATIONS 1000
#define EPSILON 0.000001

int main()
{
    int i, j, k;
    double zr, zi, xr, xi, tr, ti, s, c, w;
    double theta = 0.0;
    double radius = 1.0;

    for (i = 0; i < 100; i++)
    {
        c = cos(theta);
        s = sin(theta);
        theta += 0.01;

        zr = radius * c;
        zi = radius * s;

        xr = 0.0;
        xi = 0.0;

        for (j = 0; j < MAX_ITERATIONS; j++)
        {
            tr = zr * xr - zi * xi + xr;
            ti = -zi * xr + zr * xi + xi;

            if ((tr * tr + ti * ti) > EPSILON)
            {
                xr = tr;
                xi = ti;
                zr = xr * xr - xi * xi + zr;
                zi = 2.0 * xr * xi + zi;
            }
            else
            {
                break;
            }
        }

        w = pow(zr, 2.0) + pow(zi, 2.0);

        if (w > EPSILON)
        {
            k = 0;

            do
            {
                xr = 2.0 * xr * xi + 1.0;
                xi = 2.0 * xi * xr + 1.0;
                k++;
            }
            while ((xr * xr + xi * xi) < 4.0);

            printf("Iterations = %d\n", j);
            printf("xr = %f\n", xr);
            printf("xi = %f\n", xi);
        }
        else
        {
            printf("Outside the set\n");
        }
    }

    return 0;
}