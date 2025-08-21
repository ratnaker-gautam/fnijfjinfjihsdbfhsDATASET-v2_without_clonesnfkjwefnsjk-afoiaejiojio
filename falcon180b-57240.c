//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 1000
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0, imaginary = 0;
    double temp_real, temp_imaginary;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        temp_real = real * real - imaginary * imaginary + x;
        temp_imaginary = 2 * real * imaginary + y;
        real = temp_real;
        imaginary = temp_imaginary;
        if (real * real + imaginary * imaginary > 4) {
            break;
        }
        iterations++;
    }

    return iterations;
}

void generate_fractal(int *data) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int iterations = mandelbrot(x, y);
            data[y * WIDTH + x] = iterations;
        }
    }
}

void save_fractal(int *data, char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    fwrite(data, sizeof(int), WIDTH * HEIGHT, file);
    fclose(file);
}

int main() {
    int data[HEIGHT * WIDTH];
    generate_fractal(data);
    save_fractal(data, "mandelbrot.dat");

    return 0;
}