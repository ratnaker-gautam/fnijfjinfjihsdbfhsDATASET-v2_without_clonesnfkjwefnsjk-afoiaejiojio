//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

int main()
{
    int x, y, i, j, n, m;
    double dx, dy, cx, cy, cr, r, theta;

    n = 1000;
    m = 1000;

    cx = -1.5;
    cy = 1.0;

    cr = 2.0;
    r = 0.0;
    theta = 0.0;

    dx = cr / n;
    dy = cr / m;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            x = (int) (cx + i * dx);
            y = (int) (cy + j * dy);

            r = 0.0;
            for (theta = 0.0; r < 2.0; theta++)
            {
                if (x + r * cos(theta) < 0 || x + r * cos(theta) >= n || y + r * sin(theta) < 0 || y + r * sin(theta) >= m)
                {
                    break;
                }

                if (abs(x + r * cos(theta) - cx) + abs(y + r * sin(theta) - cy) < 1.0)
                {
                    r = 1.0;
                }
            }

            if (r == 1.0)
            {
                printf(" ");
            }
            else
            {
                printf("%c", 219);
            }
        }

        printf("\n");
    }

    return 0;
}