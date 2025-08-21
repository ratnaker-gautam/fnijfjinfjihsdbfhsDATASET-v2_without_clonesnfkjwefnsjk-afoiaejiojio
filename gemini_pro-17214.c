//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: thoughtful
#include <complex.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#define WIDTH 1024
#define HEIGHT 768
#define MAX_ITERATIONS 256

unsigned char *buffer;

static void init_buffer() {
    buffer = malloc(WIDTH * HEIGHT);
}

static void free_buffer() {
    free(buffer);
}

static bool is_in_mandelbrot(double complex c) {
    double complex z = 0;
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        z = z * z + c;
        if (cabs(z) > 2) {
            return false;
        }
    }
    return true;
}

static void generate_fractal() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double complex c = (-2.0 + 3.0 * x / WIDTH) + I * (-1.5 + 3.0 * y / HEIGHT);
            buffer[y * WIDTH + x] = is_in_mandelbrot(c) ? 0 : 255;
        }
    }
}

static void write_ppm(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(buffer, 1, WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main() {
    init_buffer();
    generate_fractal();
    write_ppm("mandelbrot.ppm");
    free_buffer();
    return 0;
}