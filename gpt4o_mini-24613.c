//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    uint8_t r, g, b;
} Color;

Color generateColor(int iter) {
    Color color;
    if (iter == MAX_ITER) {
        return (Color){0, 0, 0}; // Background color
    }
    color.r = (iter % 256);
    color.g = (iter * 5 % 256);
    color.b = (iter * 10 % 256);
    return color;
}

void generateMandelbrot(const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Failed to open file.\n");
        exit(1);
    }

    // Write PPM header
    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real_part = (x - (WIDTH/2.0)) * 4.0 / WIDTH;
            double imaginary_part = (y - (HEIGHT/2.0)) * 4.0 / HEIGHT;

            double c_real = real_part;
            double c_imaginary = imaginary_part;
            int iter;
            for (iter = 0; iter < MAX_ITER; iter++) {
                double real_squared = real_part * real_part;
                double imaginary_squared = imaginary_part * imaginary_part;
                if (real_squared + imaginary_squared > 4) break;
                imaginary_part = 2 * real_part * imaginary_part + c_imaginary;
                real_part = real_squared - imaginary_squared + c_real;
            }

            Color color = generateColor(iter);
            fwrite(&color, sizeof(Color), 1, file);
        }
    }

    fclose(file);
}

int main() {
    const char* filename = "mandelbrot.ppm";
    generateMandelbrot(filename);
    printf("Fractal image generated: %s\n", filename);
    return 0;
}