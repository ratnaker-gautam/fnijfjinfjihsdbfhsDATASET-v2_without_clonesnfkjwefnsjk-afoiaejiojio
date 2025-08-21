//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

// Function to calculate the color of a point based on the number of iterations
Color calculateColor(int iterations) {
    Color color;
    if (iterations == MAX_ITER) { // Inside the fractal
        color.r = 0;
        color.g = 0;
        color.b = 0;
    } else {
        color.r = (iterations * 9) % 256; // Create a color gradient
        color.g = (iterations * 7) % 256;
        color.b = (iterations * 5) % 256;
    }
    return color;
}

// Function to generate the Mandelbrot fractal and save it to a PPM file
void generateMandelbrot(const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening file for writing\n");
        exit(1);
    }

    // PPM file header
    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zx = 1.5 * (x - WIDTH / 2) / (0.5 * WIDTH);
            double zy = (y - HEIGHT / 2) / (0.5 * HEIGHT);
            int iterations = 0;

            while (zx * zx + zy * zy < 4.0 && iterations < MAX_ITER) {
                double tmp = zx * zx - zy * zy + -0.5; // Shift the fractal
                zy = 2.0 * zx * zy + 0.0; // y-component
                zx = tmp; // x-component
                iterations++;
            }

            Color color = calculateColor(iterations);
            fwrite(&color, sizeof(Color), 1, file);
        }
    }

    fclose(file);
}

// Function to display instructions
void displayInstructions() {
    printf("Mandelbrot Fractal Generator\n");
    printf("=============================\n");
    printf("This program generates a Mandelbrot fractal and saves it as a PPM file.\n");
    printf("Usage: ./fractal_generator <output_file>\n");
    printf("Example: ./fractal_generator mandelbrot.ppm\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayInstructions();
        return 1;
    }

    generateMandelbrot(argv[1]);
    printf("Mandelbrot fractal generated and saved to %s\n", argv[1]);

    return 0;
}