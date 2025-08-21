//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 800 
#define HEIGHT 800 
#define MAX_ITER 1000

typedef struct {
    uint8_t r, g, b;
} Color;

void save_image(const char *filename, uint8_t *image_data, int width, int height) {
    FILE *image_file = fopen(filename, "wb");
    if (!image_file) {
        printf("Could not open file for writing: %s\n", filename);
        return;
    }

    fprintf(image_file, "P6\n%d %d\n255\n", width, height);
    fwrite(image_data, sizeof(uint8_t), width * height * 3, image_file);
    fclose(image_file);
}

Color get_color(int iterations) {
    Color color;
    if (iterations == MAX_ITER) {
        return (Color){0, 0, 0}; // Black for points within the set.
    } else {
        // A simple gradient based on the number of iterations
        color.r = (iterations % 256);
        color.g = (iterations * 5) % 256;
        color.b = (iterations * 10) % 256;
    }
    return color;
}

void mandelbrot_set(uint8_t *image_data) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * (3.0 / WIDTH);
            double imag = (y - HEIGHT / 2.0) * (3.0 / HEIGHT);
            double c_real = real;
            double c_imag = imag;
            int iterations = 0;

            while (iterations < MAX_ITER && (real * real + imag * imag) < 4.0) {
                double temp_real = real * real - imag * imag + c_real;
                imag = 2 * real * imag + c_imag;
                real = temp_real;
                iterations++;
            }

            Color color = get_color(iterations);
            int pixel_index = (y * WIDTH + x) * 3;
            image_data[pixel_index] = color.r;
            image_data[pixel_index + 1] = color.g;
            image_data[pixel_index + 2] = color.b;
        }
    }
}

int main() {
    uint8_t *image_data = (uint8_t *)malloc(WIDTH * HEIGHT * 3);
    if (!image_data) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    printf("Generating Mandelbrot set...\n");
    mandelbrot_set(image_data);
    save_image("mandelbrot.ppm", image_data, WIDTH, HEIGHT);
    free(image_data);
    printf("Image saved as mandelbrot.ppm\n");
    return 0;
}