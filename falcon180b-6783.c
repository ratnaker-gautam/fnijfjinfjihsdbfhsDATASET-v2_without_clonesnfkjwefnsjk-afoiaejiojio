//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 1000
#define MAX_ITERATIONS 1000
#define THRESHOLD 4.0

int mandelbrot(int x, int y) {
    double real = (double)x / WIDTH * 3.0 - 2.0;
    double imag = (double)y / HEIGHT * 2.0 - 1.0;
    int iterations = 0;
    double zx = 0.0, zy = 0.0;

    while (iterations < MAX_ITERATIONS && pow(zx, 2.0) + pow(zy, 2.0) < THRESHOLD) {
        double temp = pow(zx, 2.0) - pow(zy, 2.0) + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations % 8;
}

void generate_mandelbrot(char* filename) {
    FILE* fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: could not create file '%s'.\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int value = mandelbrot(x, y);
            fprintf(fp, "%d ", value);
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    char filename[20];
    sprintf(filename, "mandelbrot_%d.bmp", rand() % 1000);
    generate_mandelbrot(filename);

    printf("Generated %s.\n", filename);

    return 0;
}