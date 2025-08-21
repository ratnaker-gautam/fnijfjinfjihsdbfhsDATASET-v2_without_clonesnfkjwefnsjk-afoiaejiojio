//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0.0, imag = 0.0;
    double temp_real, temp_imag;

    for (int i = 0; i < MAX_ITERATIONS; ++i) {
        temp_real = real * real - imag * imag + (double) x / WIDTH;
        temp_imag = 2.0 * real * imag + (double) y / HEIGHT;
        real = temp_real;
        imag = temp_imag;

        if (real * real + imag * imag > 4.0) {
            return iterations;
        }

        ++iterations;
    }

    return iterations;
}

void generate_fractal(int *data) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int iterations = mandelbrot(x, y);

            if (iterations == MAX_ITERATIONS) {
                data[(y * WIDTH) + x] = 0;
            } else {
                data[(y * WIDTH) + x] = iterations % 8;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    int *data = (int *) malloc(WIDTH * HEIGHT * sizeof(int));

    if (!data) {
        printf("Error: Failed to allocate memory.\n");
        return 1;
    }

    generate_fractal(data);

    FILE *file = fopen("fractal.bmp", "wb");

    if (!file) {
        printf("Error: Failed to open file.\n");
        free(data);
        return 1;
    }

    fwrite("BM", 1, 2, file);
    fwrite(&data, sizeof(int), WIDTH * HEIGHT, file);
    fwrite(&data, sizeof(int), WIDTH * HEIGHT, file);
    fwrite(&data, sizeof(int), WIDTH * HEIGHT, file);

    fclose(file);
    free(data);

    return 0;
}