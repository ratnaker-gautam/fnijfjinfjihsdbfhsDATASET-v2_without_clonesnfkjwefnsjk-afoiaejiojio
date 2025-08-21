//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_PALETTE_SIZE 256

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0, imag = 0;
    double temp;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        temp = pow(real, 2) + pow(imag, 2);
        if (temp > 4) {
            return iterations;
        }
        real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        iterations++;
    }

    return iterations;
}

void generate_fractal(int *pixels, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int value = mandelbrot(x, y);
            int color = value % COLOR_PALETTE_SIZE;

            pixels[y * width + x] = color;
        }
    }
}

int main() {
    int *pixels = malloc(WIDTH * HEIGHT * sizeof(int));
    if (pixels == NULL) {
        printf("Error: Failed to allocate memory for pixels.\n");
        exit(1);
    }

    generate_fractal(pixels, WIDTH, HEIGHT);

    FILE *image_file = fopen("fractal.bmp", "wb");
    if (image_file == NULL) {
        printf("Error: Failed to open image file for writing.\n");
        exit(1);
    }

    fwrite("BM", 1, 2, image_file);
    fwrite(&(int){ 0 }, 4, 1, image_file);
    fwrite(&(int){ 54 + 40 * (3 * WIDTH - 1) / 4 }, 4, 1, image_file);
    fwrite(&(int){ HEIGHT }, 4, 1, image_file);
    fwrite(&(int){ 24 }, 4, 1, image_file);

    for (int y = HEIGHT - 1; y >= 0; y--) {
        fwrite(pixels + y * WIDTH, 3, WIDTH, image_file);
    }

    fclose(image_file);

    printf("Fractal generated successfully!\n");

    free(pixels);

    return 0;
}