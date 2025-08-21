//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x, y, i, j, n, m;
    double dx, dy, cx, cy, r, theta;

    printf("Enter the number of iterations: ");
    scanf("%d", &n);

    printf("Enter the number of points: ");
    scanf("%d", &m);

    dx = dy = 0.01;
    cx = cy = 0.0;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            r = 0.0;
            theta = 0.0;

            for (x = -m/2; x <= m/2; x++)
            {
                for (y = -m/2; y <= m/2; y++)
                {
                    cx = x * dx;
                    cy = y * dy;

                    r = cx * cx + cy * cy;
                    theta = atan2(cy, cx);

                    if (r < 2.0)
                    {
                        printf("%c", '*');
                    }
                    else
                    {
                        printf("%c", '.');
                    }
                }
            }

            printf("\n");
        }
    }

    return 0;
}