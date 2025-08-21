//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 8

int mandelbrot(int x, int y) {
    int iterations = 0;
    int real = 0;
    int imaginary = 0;

    for (int i = 0; i < MAX_ITERATIONS; ++i) {
        real = real*real - imaginary*imaginary + x;
        imaginary = 2*real*imaginary + y;

        if (real*real + imaginary*imaginary > 4) {
            return iterations;
        }

        ++iterations;
    }

    return iterations;
}

void generate_mandelbrot(int* pixels, int width, int height) {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int color = mandelbrot(x, y);

            if (color == MAX_ITERATIONS) {
                pixels[y*width+x] = 0;  // black
            } else {
                int index = color % COLOR_COUNT;
                pixels[y*width+x] = (index << 16) | (index << 8) | index;  // red, green, blue
            }
        }
    }
}

int main(int argc, char** argv) {
    srand(time(NULL));

    int* pixels = (int*)malloc(WIDTH * HEIGHT * sizeof(int));

    generate_mandelbrot(pixels, WIDTH, HEIGHT);

    FILE* file = fopen("mandelbrot.bmp", "wb");

    fwrite("BM", 2, 1, file);
    fwrite(&(int){ 0 }, 4, 1, file);
    fwrite(&(int){ 54 + 40 }, 4, 1, file);
    fwrite(&(int){ WIDTH }, 4, 1, file);
    fwrite(&(int){ HEIGHT }, 4, 1, file);
    fwrite(&(int){ 1 }, 2, 1, file);
    fwrite(&(int){ 24 }, 2, 1, file);

    for (int i = 0; i < HEIGHT; ++i) {
        fwrite(pixels + i*WIDTH, 3, WIDTH, file);
    }

    fclose(file);

    free(pixels);

    return 0;
}