//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0.0;
    double imaginary = 0.0;
    while (iterations < MAX_ITERATIONS && pow(real, 2.0) + pow(imaginary, 2.0) < 4.0) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2.0 * real * imaginary + y;
        real = temp_real;
        iterations++;
    }
    return iterations;
}

void generate_fractal(int *data) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int iterations = mandelbrot(x, y);
            data[y * WIDTH + x] = iterations % 8;
        }
    }
}

void save_bmp(const char *filename, int *data) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error: could not save file.\n");
        exit(1);
    }

    fwrite("BM", 2, 1, file);
    fwrite(&(int){ 0 }, 4, 1, file);
    fwrite(&(int){ 54 + 40 + 0 + 0 + WIDTH * 3 }, 4, 1, file);
    fwrite(&(int){ 40 }, 4, 1, file);
    fwrite(&(int){ HEIGHT }, 4, 1, file);
    fwrite(&(int){ 1 }, 2, 1, file);
    fwrite(&(int){ 24 }, 2, 1, file);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int value = data[y * WIDTH + x];
            fwrite(&value, 1, 1, file);
        }
    }

    fclose(file);
}

int main() {
    int *data = malloc(WIDTH * HEIGHT * sizeof(int));
    generate_fractal(data);
    save_bmp("mandelbrot.bmp", data);
    free(data);
    return 0;
}