//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 256

// Function to generate fractal image
void generate_fractal(int x, int y, int width, int height, int max_iterations, int *pixels) {
    int real = x;
    int imag = y;
    int i;
    for (i = 0; i < max_iterations; i++) {
        int temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        if (real * real + imag * imag > 4) {
            pixels[(y * width + x) * 3] = i % COLOR_COUNT;
            pixels[(y * width + x) * 3 + 1] = i % COLOR_COUNT;
            pixels[(y * width + x) * 3 + 2] = i % COLOR_COUNT;
            break;
        }
    }
}

// Function to save fractal image to a file
void save_fractal_to_file(int width, int height, int *pixels, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: Failed to open file '%s'.\n", filename);
        exit(1);
    }
    fwrite(pixels, sizeof(int), width * height * 3, fp);
    fclose(fp);
}

int main() {
    int width = WIDTH;
    int height = HEIGHT;
    int max_iterations = MAX_ITERATIONS;
    int *pixels = malloc(width * height * 3 * sizeof(int));
    if (!pixels) {
        printf("Error: Failed to allocate memory.\n");
        exit(1);
    }

    // Generate fractal image
    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            generate_fractal(x, y, width, height, max_iterations, pixels);
        }
    }

    // Save fractal image to a file
    save_fractal_to_file(width, height, pixels, "fractal.png");

    free(pixels);
    return 0;
}