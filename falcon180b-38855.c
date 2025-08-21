//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: thoughtful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0, imag = 0;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;

        if (real * real + imag * imag > 4) {
            break;
        }

        iterations++;
    }

    return iterations;
}

void generate_fractal(int* buffer) {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int iterations = mandelbrot(x, y);
            int color = iterations % 8 * 32;

            buffer[y * WIDTH + x] = color;
        }
    }
}

int main() {
    int* buffer = (int*)malloc(WIDTH * HEIGHT * sizeof(int));
    generate_fractal(buffer);

    FILE* fp = fopen("fractal.ppm", "wb");
    if (!fp) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color = buffer[y * WIDTH + x];
            fprintf(fp, "%c%c%c ", (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
        }
    }

    fclose(fp);

    free(buffer);

    return 0;
}