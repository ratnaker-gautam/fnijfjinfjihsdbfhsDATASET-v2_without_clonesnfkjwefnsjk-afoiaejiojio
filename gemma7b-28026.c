//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int x, y, i, j, n, m, a, b, c, d;
    float x1, x2, y1, y2, r, g, bgr, hue, sat, value;

    x = 1024;
    y = 768;

    for (i = 0; i < x; i++)
    {
        for (j = 0; j < y; j++)
        {
            n = 0;
            m = 0;
            a = 0;
            b = 0;
            c = 0;
            d = 0;

            for (r = -2.0; r <= 2.0; r++)
            {
                x1 = i + r;
                y1 = j - 1.5;
                x2 = x1 + 0.01;
                y2 = y1 + 0.01;

                for (g = -2.0; g <= 2.0; g++)
                {
                    if (x1 - x2 * cos(g) < 0.0 && x1 - x2 * cos(g) > -0.0 && y1 - y2 * sin(g) < 0.0 && y1 - y2 * sin(g) > -0.0)
                    {
                        n++;
                    }
                }
            }

            if (n > m)
            {
                m = n;
            }

            bgr = 255 - m * 2.55;
            hue = 0.0;
            sat = 100.0;
            value = 255.0;

            printf("%d %d %d ", bgr, hue, sat);
        }
    }

    return 0;
}