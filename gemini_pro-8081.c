//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <complex.h>
#include <math.h>

typedef struct {
    double complex c;
    uint8_t r, g, b;
} pixel_t;

pixel_t mandelbrot(double complex c, int max_iter) {
    double complex z = 0;
    pixel_t pixel = {c, 0, 0, 0};

    for (int i = 0; i < max_iter; i++) {
        z = z * z + c;
        if (cabs(z) > 2) {
            double t = i / (double)max_iter;
            pixel.r = (uint8_t)(9 * (1 - t) * t * t * t * 255);
            pixel.g = (uint8_t)(15 * (1 - t) * (1 - t) * t * t * 255);
            pixel.b = (uint8_t)(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);
            break;
        }
    }

    return pixel;
}

int main(int argc, char **argv) {
    int width = 1024, height = 768;
    int max_iter = 1000;

    FILE *fp = fopen("mandelbrot.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    double xmin = -2.0, xmax = 1.0;
    double ymin = -1.5, ymax = 1.5;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double complex c = xmin + (xmax - xmin) * x / width + (ymax - ymin) * y / height * I;
            pixel_t pixel = mandelbrot(c, max_iter);
            fwrite(&pixel, sizeof(pixel), 1, fp);
        }
    }

    fclose(fp);

    return 0;
}