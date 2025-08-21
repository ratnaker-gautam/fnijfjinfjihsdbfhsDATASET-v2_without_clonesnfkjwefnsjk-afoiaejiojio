//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: shape shifting
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

typedef struct {
    double real;
    double imag;
} complex_t;

complex_t complex_add(complex_t a, complex_t b) {
    return (complex_t) { .real = a.real + b.real, .imag = a.imag + b.imag };
}

complex_t complex_mul(complex_t a, complex_t b) {
    return (complex_t) { .real = a.real * b.real - a.imag * b.imag, .imag = a.real * b.imag + a.imag * b.real };
}

int main() {
    int width = 800;
    int height = 600;
    double zoom = 1.0;
    double offset_x = 0.0;
    double offset_y = 0.0;
    int max_iterations = 100;

    unsigned char *pixels = malloc(width * height * 3);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double cx = (x - width / 2) / (zoom * width) + offset_x;
            double cy = (y - height / 2) / (zoom * height) + offset_y;

            complex_t c = { .real = cx, .imag = cy };
            complex_t z = { .real = 0.0, .imag = 0.0 };

            int iterations = 0;
            while (z.real * z.real + z.imag * z.imag <= 4 && iterations < max_iterations) {
                z = complex_add(complex_mul(z, z), c);
                iterations++;
            }

            int color = iterations % 256;
            pixels[3 * (y * width + x) + 0] = color;
            pixels[3 * (y * width + x) + 1] = color;
            pixels[3 * (y * width + x) + 2] = color;
        }
    }

    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", width, height);
    fwrite(pixels, width * height * 3, 1, fp);
    fclose(fp);
    free(pixels);
    return 0;
}