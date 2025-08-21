//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 256

typedef struct {
    int x;
    int y;
    int iterations;
    int color;
} pixel;

void generate_fractal(int* buffer, int width, int height) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            int x = (j - width / 2) * 4 / width - 2;
            int y = (i - height / 2) * 4 / height - 2;
            int iterations = mandelbrot(x, y);
            buffer[i * width + j] = iterations;
        }
    }
}

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0.0;
    double imag = 0.0;
    while (iterations < MAX_ITERATIONS && pow(real, 2) + pow(imag, 2) <= 4.0) {
        double temp_real = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp_real;
        iterations++;
    }
    return iterations;
}

void save_image(int* buffer, int width, int height, char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        printf("Error: could not save image\n");
        exit(1);
    }
    fprintf(file, "P6\n%d %d\n255\n", width, height);
    for (int i = 0; i < height; i++) {
        fwrite(buffer + i * width, sizeof(int), width, file);
    }
    fclose(file);
}

int main() {
    srand(time(NULL));
    int* buffer = malloc(WIDTH * HEIGHT * sizeof(int));
    generate_fractal(buffer, WIDTH, HEIGHT);
    save_image(buffer, WIDTH, HEIGHT, "fractal.bmp");
    free(buffer);
    return 0;
}