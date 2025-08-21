//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: mind-bending
#include <stdlib.h>
#include <math.h>

int main()
{
    int x, y, i, j, n, m;
    double dx, dy, x1, x2, y1, y2;

    n = 1000;
    m = 1000;
    dx = 0.005;
    dy = 0.005;
    x1 = -1.5;
    x2 = 1.5;
    y1 = -1.0;
    y2 = 1.0;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            x = (int)(x1 + dx * i);
            y = (int)(y1 + dy * j);

            if (x >= 0 && x < m && y >= 0 && y < n)
            {
                int z = 0;
                for (int k = 0; k < 255; k++)
                {
                    if (x + k * dx >= x1 && x + k * dx <= x2 && y + k * dy >= y1 && y + k * dy <= y2)
                    {
                        z++;
                    }
                }

                if (z > 1)
                {
                    printf("%c ", 255 - z);
                }
                else
                {
                    printf(" ");
                }
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}