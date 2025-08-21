//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int x, y, i, j, n, m;
    float x1, x2, y1, y2, c, r, g, b;

    system("clear");

    printf("Generating Fractal...\n");

    n = 500;
    m = 500;

    x1 = -1.5f;
    x2 = 1.5f;
    y1 = -1.0f;
    y2 = 1.0f;

    c = 0.6f;
    r = 0.0f;
    g = 0.0f;
    b = 0.0f;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            int iterations = 0;

            float x_c = x1 + (x2 - x1) * (i / (float)n);
            float y_c = y1 + (y2 - y1) * (j / (float)m);

            while (iterations < 255 && abs(c - pow(x_c, 2) - pow(y_c, 2)) > 0.001)
            {
                float z = c + pow(x_c, 2) + pow(y_c, 2);
                x_c = x_c - (r * z) * x_c;
                y_c = y_c - (r * z) * y_c;
                iterations++;
            }

            int color = iterations;

            printf("%c", color);
        }
        printf("\n");
    }

    printf("Fractal Generated!\n");

    return 0;
}