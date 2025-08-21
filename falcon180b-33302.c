//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

// Function to calculate the Mandelbrot set
void mandelbrot(int x, int y, int max_iterations, unsigned char *buffer) {
    double real = (double)x / WIDTH;
    double imag = (double)y / HEIGHT;
    double zx = 0.0, zy = 0.0;
    int iterations = 0;

    while (iterations < max_iterations && zx * zx + zy * zy < 4.0) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    if (iterations == max_iterations) {
        buffer[y * WIDTH + x] = 0; // Black pixel
    } else {
        buffer[y * WIDTH + x] = iterations % 8; // Grayscale pixel
    }
}

// Function to generate the Mandelbrot set image
void generate_image(unsigned char *buffer) {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            double real = (double)x / WIDTH;
            double imag = (double)y / HEIGHT;
            mandelbrot(x, y, MAX_ITERATIONS, buffer);
        }
    }
}

int main() {
    srand(time(NULL));

    unsigned char *buffer = (unsigned char *)malloc(WIDTH * HEIGHT);
    if (buffer == NULL) {
        printf("Error: Failed to allocate memory.\n");
        return 1;
    }

    generate_image(buffer);

    // Save the image as a PPM file
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    if (fp == NULL) {
        printf("Error: Failed to open file.\n");
        free(buffer);
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        fprintf(fp, "%d ", buffer[i]);
    }

    fclose(fp);
    free(buffer);

    return 0;
}