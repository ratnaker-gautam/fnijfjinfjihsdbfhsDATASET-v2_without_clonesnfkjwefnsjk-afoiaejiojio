//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

int mandelbrot(double x, double y)
{
    int iter = 0;
    double real = 0, imag = 0;

    while (iter < MAX_ITER && abs(real) + abs(imag) < 2.0) {
        double temp_real = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp_real;
        iter++;
    }

    return iter;
}

void draw_fractal()
{
    FILE *fp;
    int i, j, k, x, y, iter;
    double dx = (3.0 / WIDTH) * 2.0 / 3.0;
    double dy = (2.0 / HEIGHT) * 1.0 / 2.0;

    fp = fopen("fractal.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            x = (double)j * dx - 1.5;
            y = (double)i * dy - 1.0;
            iter = mandelbrot(x, y);

            if (iter == MAX_ITER) {
                fprintf(fp, "0 0 0\n");
            } else {
                k = iter % 8;
                if (k == 0)
                    fprintf(fp, "0 0 255\n");
                else if (k == 1)
                    fprintf(fp, "0 128 0\n");
                else if (k == 2)
                    fprintf(fp, "128 128 128\n");
                else if (k == 3)
                    fprintf(fp, "128 0 128\n");
                else if (k == 4)
                    fprintf(fp, "0 128 128\n");
                else if (k == 5)
                    fprintf(fp, "255 0 0\n");
                else if (k == 6)
                    fprintf(fp, "255 128 0\n");
                else
                    fprintf(fp, "255 0 128\n");
            }
        }
    }

    fclose(fp);
}

int main()
{
    draw_fractal();

    return 0;
}