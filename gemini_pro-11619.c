//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 255

static FILE *outfile;

static void setPixel(int x, int y, unsigned char col) {
    fseek(outfile, (x + WIDTH * y) * 3, SEEK_SET);
    fputc((col >> 6) & 3, outfile);
    fputc((col >> 4) & 3, outfile);
    fputc((col >> 2) & 3, outfile);
}

static void mandel(double Cx, double Cy, double zx, double zy) {
    double tmp;
    int n;

    for (n = 0; n < MAX_ITER; n++) {
        tmp = zx * zx - zy * zy + Cx;
        zy = 2.0 * zx * zy + Cy;
        zx = tmp;
        if (zx * zx + zy * zy > 4.0) {
            setPixel(n, n, n);
            break;
        }
    }
}

int main(void) {
    int x, y;
    double Cx, Cy, zx, zy;

    outfile = fopen("mandel.ppm", "wb");
    fprintf(outfile, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (y = 0; y < HEIGHT; y++) {
        Cy = -2.0 + (double)y * 3.0 / HEIGHT;
        for (x = 0; x < WIDTH; x++) {
            Cx = -1.5 + (double)x * 3.0 / WIDTH;
            zx = 0.0;
            zy = 0.0;
            mandel(Cx, Cy, zx, zy);
        }
    }

    fclose(outfile);

    return 0;
}