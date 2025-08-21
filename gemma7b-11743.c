//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define MAX 1024

void fractal_generation(int x, int y)
{
    int i, j, count = 0, pixel_x, pixel_y;

    for (i = -x; i <= x; i++)
    {
        for (j = -y; j <= y; j++)
        {
            pixel_x = x + i;
            pixel_y = y + j;

            if (pixel_x >= 0 && pixel_x < MAX && pixel_y >= 0 && pixel_y < MAX)
            {
                count = fractal_distance(pixel_x, pixel_y);

                if (count <= 2)
                {
                    printf(" ");
                }
                else
                {
                    printf("#");
                }
            }
        }
    }

    printf("\n");
}

int fractal_distance(int x, int y)
{
    int i, distance = 0;

    for (i = 0; i < 2; i++)
    {
        distance += abs(x - (-1) * i) + abs(y - i);
    }

    return distance;
}

int main()
{
    fractal_generation(512, 512);

    return 0;
}