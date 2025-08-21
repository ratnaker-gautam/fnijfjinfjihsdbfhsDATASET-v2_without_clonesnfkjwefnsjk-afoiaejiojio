//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of iterations for the fractal generation
#define MAX_ITERATIONS 1000

// Define the size of the fractal image
#define IMAGE_WIDTH 800
#define IMAGE_HEIGHT 800

// Define the coordinates of the fractal
#define REAL_MIN -2.0
#define REAL_MAX 1.0
#define IMAG_MIN -1.5
#define IMAG_MAX 1.5

// Define the colors for the fractal
#define BLACK 0
#define WHITE 255
#define RED 255
#define BLUE 0
#define GREEN 0

// Define the function to generate the fractal
void generate_fractal(int x, int y, int iterations) {
    double real = REAL_MIN + (REAL_MAX - REAL_MIN) * x / IMAGE_WIDTH;
    double imag = IMAG_MIN + (IMAG_MAX - IMAG_MIN) * y / IMAGE_HEIGHT;
    double zx = 0.0, zy = 0.0;
    int i;

    for (i = 0; i < iterations; i++) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;

        if (zx * zx + zy * zy > 4.0) {
            break;
        }
    }

    if (i == MAX_ITERATIONS) {
        printf("Point (%d, %d) is black\n", x, y);
    } else {
        printf("Point (%d, %d) is %d\n", x, y, iterations);
    }
}

// Define the main function to generate the fractal image
int main() {
    int x, y;

    // Open the output file for writing
    FILE *output_file = fopen("fractal.ppm", "wb");

    if (output_file == NULL) {
        printf("Error: could not open output file\n");
        return 1;
    }

    // Write the header of the output file
    fprintf(output_file, "P6\n%d %d\n255\n", IMAGE_WIDTH, IMAGE_HEIGHT);

    // Iterate over each pixel in the image
    for (y = 0; y < IMAGE_HEIGHT; y++) {
        for (x = 0; x < IMAGE_WIDTH; x++) {
            // Generate the fractal for this pixel
            generate_fractal(x, y, MAX_ITERATIONS);
        }
    }

    // Close the output file
    fclose(output_file);

    return 0;
}