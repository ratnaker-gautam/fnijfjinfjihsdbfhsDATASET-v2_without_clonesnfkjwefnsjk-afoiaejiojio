//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <signal.h>
#include <string.h>
#include <time.h>

clock_t t;
int w, h;
double rx, ry;

void on_signal(int s) { exit(s); }

int mandelbrot(double c_re, double c_im)
{
    double z_re = 0, z_im = 0;
    int n;
    for (n = 0; n < 1000; n++)
    {
        double z_re2 = z_re * z_re - z_im * z_im;
        double z_im2 = 2 * z_re * z_im;
        z_re = z_re2 + c_re;
        z_im = z_im2 + c_im;
        if (z_re * z_re + z_im * z_im > 4)
            return n;
    }
    return 0;
}

void render()
{
    printf("P2\n%d %d\n255\n", w, h);
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            double c_re = rx + (double)x / w * 3 - 2;
            double c_im = ry + (double)y / h * 3 - 1.5;
            int n = mandelbrot(c_re, c_im);
            printf("%d ", n * 255 / 1000);
        }
        printf("\n");
    }
}

int main(int argc, char **argv)
{
    signal(SIGINT, on_signal);
    t = clock();
    srandom(time(0));
    w = random() % 1024 + 64;
    h = random() % 1024 + 64;
    rx = (double)random() / RAND_MAX * 4 - 2;
    ry = (double)random() / RAND_MAX * 3 - 1.5;
    printf("Time: %f\n", (double)(clock() - t) / CLOCKS_PER_SEC);
    render();
    return 0;
}