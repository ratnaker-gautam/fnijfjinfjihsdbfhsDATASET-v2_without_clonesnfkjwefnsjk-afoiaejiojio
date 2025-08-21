//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 100

void draw_pixel(int x, int y, int color)
{
    printf("%c%c%c", color >> 16 & 0xFF, color >> 8 & 0xFF, color & 0xFF);
}

void draw_fractal(int x, int y, int color, int iterations)
{
    if (iterations == MAX_ITERATIONS)
    {
        draw_pixel(x, y, color);
        return;
    }

    int c_real = 0;
    int c_imaginary = 0;
    int z_real = 0;
    int z_imaginary = 0;

    for (int i = 0; i < iterations; i++)
    {
        int temp_real = c_real * c_real - c_imaginary * c_imaginary + x;
        int temp_imaginary = 2 * c_real * c_imaginary + y;

        c_real = temp_real;
        c_imaginary = temp_imaginary;

        if (c_real * c_real + c_imaginary * c_imaginary > 4)
        {
            draw_fractal(x + c_real, y + c_imaginary, color, iterations + 1);
        }
    }
}

int main()
{
    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            int color = (x << 16) | (y << 8) | 0xFF;
            draw_fractal(x, y, color, 0);
        }
    }

    return 0;
}