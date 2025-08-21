//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_MAX 255

// Function to calculate the color of a pixel based on its position in the fractal
int get_color(int x, int y) {
    int iterations = 0;
    double real = 0, imag = 0;

    while (iterations < MAX_ITERATIONS && (real * real + imag * imag) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    int r = iterations % COLOR_MAX;
    int g = iterations % COLOR_MAX;
    int b = iterations % COLOR_MAX;

    return (r << 16) | (g << 8) | b;
}

// Function to generate the fractal image and save it to a file
void generate_fractal(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int color = get_color(x, y);
            fputc(color >> 16 & 0xFF, fp);
            fputc(color >> 8 & 0xFF, fp);
            fputc(color & 0xFF, fp);
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    char filename[20];
    sprintf(filename, "fractal_%d.bmp", rand());
    generate_fractal(filename);

    printf("Fractal image saved as '%s'\n", filename);
    return 0;
}