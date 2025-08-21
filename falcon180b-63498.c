//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0.0;
    double imag = 0.0;
    while (iterations < MAX_ITERATIONS && abs(real) + abs(imag) < 2.0) {
        double temp_real = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp_real;
        iterations++;
    }
    return iterations;
}

void draw_mandelbrot(int *image) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int iterations = mandelbrot(x, y);
            int color = iterations % 8 * 32;
            image[y * WIDTH + x] = color;
        }
    }
}

int main() {
    int *image = malloc(WIDTH * HEIGHT * sizeof(int));
    if (image == NULL) {
        printf("Error allocating memory\n");
        return 1;
    }
    srand(time(NULL));
    draw_mandelbrot(image);
    FILE *fp = fopen("mandelbrot.bmp", "wb");
    if (fp == NULL) {
        printf("Error creating file\n");
        return 1;
    }
    fwrite(image, sizeof(int), WIDTH * HEIGHT, fp);
    fclose(fp);
    printf("Image saved to mandelbrot.bmp\n");
    free(image);
    return 0;
}