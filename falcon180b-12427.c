//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 256

int rand_color() {
    return rand() % COLOR_COUNT;
}

void draw_pixel(int x, int y, int color) {
    printf("%c%c%c", color >> 16 & 0xFF, color >> 8 & 0xFF, color & 0xFF);
}

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && pow(real, 2) + pow(imag, 2) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

int main() {
    srand(time(NULL));

    FILE* fp = fopen("fractal.ppm", "wb");
    if (!fp) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, COLOR_COUNT - 1);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color = rand_color();
            int iterations = mandelbrot(x / WIDTH * 3.5 - 2.5, y / HEIGHT * 2 - 1);
            iterations = iterations % COLOR_COUNT;
            draw_pixel(x, y, iterations << 8 | color);
        }
    }

    fclose(fp);
    printf("Fractal generated successfully!\n");
    return 0;
}