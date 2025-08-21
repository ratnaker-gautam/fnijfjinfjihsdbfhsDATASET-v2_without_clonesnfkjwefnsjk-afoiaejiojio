//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define MAX_ITER 1000
#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 255

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    int x;
    int y;
    int color;
} Pixel;

void draw_pixel(Pixel *pixel, int *buffer, int width, int height) {
    int x = pixel->x;
    int y = pixel->y;
    int color = pixel->color;
    if (x >= 0 && x < width && y >= 0 && y < height) {
        buffer[y * width + x] = color;
    }
}

void draw_fractal(int *buffer, int width, int height) {
    double real = -2.0;
    double imag = 1.0;
    double x = 0.0;
    double y = 0.0;
    int color = 0;
    for (int i = 0; i < MAX_ITER; i++) {
        double new_real = real * real - imag * imag + x;
        double new_imag = 2.0 * real * imag + y;
        real = new_real;
        imag = new_imag;
        x = real;
        y = imag;
        if (x * x + y * y > 4.0) {
            color = i % MAX_COLOR;
            break;
        }
    }
    Point point = {x, y};
    Pixel pixel = {point.x, point.y, color};
    draw_pixel(&pixel, buffer, width, height);
}

int main() {
    int *buffer = (int *)malloc(WIDTH * HEIGHT * sizeof(int));
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        buffer[i] = 0;
    }
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            draw_fractal(buffer, WIDTH, HEIGHT);
        }
    }
    FILE *fp = fopen("fractal.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }
    fwrite(buffer, sizeof(int), WIDTH * HEIGHT, fp);
    fclose(fp);
    free(buffer);
    return 0;
}