//Gemma-7B DATASET v1.0 Category: Fractal Generation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITERATIONS 255

void fractal_generation(int x, int y, int iterations)
{
    int r, g, b;

    if (iterations > MAX_ITERATIONS)
    {
        return;
    }

    r = g = b = 0;

    for (int i = 0; i < MAX_ITERATIONS; i++)
    {
        int z = x + i * y;
        int w = z * z + y * i;

        if (w % 2 == 0)
        {
            r++;
        }

        if (w % 3 == 0)
        {
            g++;
        }

        if (w % 5 == 0)
        {
            b++;
        }
    }

    printf("(%d, %d, %d)\n", r, g, b);
}

int main()
{
    for (int x = 0; x < 1024; x++)
    {
        for (int y = 0; y < 1024; y++)
        {
            fractal_generation(x, y, 0);
        }
    }

    return 0;
}