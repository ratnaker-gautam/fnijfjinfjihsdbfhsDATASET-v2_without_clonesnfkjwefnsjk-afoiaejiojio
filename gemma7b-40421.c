//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 1024
#define HEIGHT 1024

int main()
{
    int x, y, i, j, c = 0;
    double dx, dy, d, r, g, b, x1, x2, y1, y2;

    dx = dy = d = 0.01;
    r = g = b = 0.0;
    x1 = x2 = y1 = y2 = 0.0;

    for (i = 0; i < WIDTH; i++)
    {
        for (j = 0; j < HEIGHT; j++)
        {
            c = 0;
            for (x = -r; x <= r; x++)
            {
                for (y = -r; y <= r; y++)
                {
                    x1 = x + dx;
                    x2 = x - dx;
                    y1 = y + dy;
                    y2 = y - dy;

                    if ( (x1 >= 0 && x1 < WIDTH) && (x2 >= 0 && x2 < WIDTH) && (y1 >= 0 && y1 < HEIGHT) && (y2 >= 0 && y2 < HEIGHT) )
                    {
                        if ( abs(x - x1) + abs(y - y1) <= d && abs(x - x2) + abs(y - y2) <= d )
                        {
                            c++;
                        }
                    }
                }
            }

            if (c > 0)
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