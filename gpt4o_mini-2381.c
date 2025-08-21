//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    uint8_t r, g, b;
} Color;

Color getColor(int iterations) {
    Color color;
    if (iterations == MAX_ITER) {
        return (Color){0, 0, 0}; // Black for points in the set
    }
    float t = (float)iterations / MAX_ITER;
    color.r = (uint8_t)(9 * (1 - t) * t * t * t * 255);
    color.g = (uint8_t)(15 * (1 - t) * (1 - t) * t * t * 255);
    color.b = (uint8_t)(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);
    return color;
}

void generateMandelbrot(uint8_t *image) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double zx = 0.0;
            double zy = 0.0;
            double cx = ((double)x / WIDTH) * 3.0 - 2.0; // Map x to [-2.0, 1.0]
            double cy = ((double)y / HEIGHT) * 3.0 - 1.5; // Map y to [-1.5, 1.5]
            int iterations = 0;

            while (zx * zx + zy * zy < 4.0 && iterations < MAX_ITER) {
                double tmp = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                zx = tmp;
                iterations++;
            }

            Color color = getColor(iterations);
            image[(y * WIDTH + x) * 3 + 0] = color.r; // Red
            image[(y * WIDTH + x) * 3 + 1] = color.g; // Green
            image[(y * WIDTH + x) * 3 + 2] = color.b; // Blue
        }
    }
}

void saveImage(const char *filename, uint8_t *image) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Error opening file");
        exit(1);
    }
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 3, WIDTH * HEIGHT, fp);
    fclose(fp);
}

int main() {
    uint8_t *image = malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        perror("Unable to allocate memory for image");
        return 1;
    }

    generateMandelbrot(image);
    saveImage("mandelbrot.ppm", image);

    free(image);
    printf("Mandelbrot set image generated: mandelbrot.ppm\n");
    return 0;
}