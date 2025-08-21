//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define MAX 1024

int main()
{
    int x, y, i, j, n, m, a, b, c;
    float x1, x2, y1, y2, r, g, bgr, hue;

    x = y = n = m = 0;
    a = b = c = 0;
    r = g = bgr = hue = 0.0f;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            x = (i - MAX / 2) * 2;
            y = (j - MAX / 2) * 2;

            n = 0;
            m = 0;

            for (a = -2; a <= 2; a++)
            {
                for (b = -2; b <= 2; b++)
                {
                    for (c = -2; c <= 2; c++)
                    {
                        if (x + a >= 0 && x + a < MAX && y + b >= 0 && y + b < MAX)
                        {
                            if (x + a == x && y + b == y)
                            {
                                m++;
                            }
                        }
                    }
                }
            }

            if (m > n)
            {
                x1 = (float)x;
                y1 = (float)y;
                x2 = (float)(x + 1);
                y2 = (float)(y + 1);

                hue = (float)rand() / (float)RAND_MAX;
                r = (float)rand() / (float)RAND_MAX;
                g = (float)rand() / (float)RAND_MAX;
                bgr = (float)rand() / (float)RAND_MAX;

                printf("C(%f, %f), F(%f, %f), H(%f), RGB(%f, %f, %f)\n", x1, y1, x2, y2, hue, r, g, bgr);
            }
        }
    }

    return 0;
}