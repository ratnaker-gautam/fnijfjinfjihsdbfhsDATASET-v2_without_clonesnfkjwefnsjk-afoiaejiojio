//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 255

typedef struct {
    double min_real;
    double max_real;
    double min_imag;
    double max_imag;
} MandelbrotSetParams;

void generate_mandelbrot_set(MandelbrotSetParams params, unsigned char *pixels) {
    int x, y;
    double cx, cy, zx, zy, temp;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            cx = params.min_real + x * (params.max_real - params.min_real) / WIDTH;
            cy = params.min_imag + y * (params.max_imag - params.min_imag) / HEIGHT;

            zx = 0.0;
            zy = 0.0;
            int iterations = 0;

            while (zx * zx + zy * zy < 4.0 && iterations < MAX_ITERATIONS) {
                temp = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                zx = temp;
                iterations++;
            }

            if (iterations == MAX_ITERATIONS) {
                pixels[y * WIDTH + x] = 0;
            } else {
                pixels[y * WIDTH + x] = iterations;
            }
        }
    }
}

void write_ppm_image(const char *filename, unsigned char *pixels) {
    FILE *fp = fopen(filename, "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(pixels, sizeof(unsigned char), WIDTH * HEIGHT * 3, fp);
    fclose(fp);
}

int main() {
    MandelbrotSetParams params = {-2.0, 1.0, -1.5, 1.5};
    unsigned char *pixels = malloc(WIDTH * HEIGHT * sizeof(unsigned char));
    generate_mandelbrot_set(params, pixels);
    write_ppm_image("mandelbrot.ppm", pixels);
    free(pixels);
    return 0;
}