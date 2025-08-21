//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

// Function to generate fractal
void generate_fractal(int x, int y, int width, int height, int max_iterations) {
    double real = (double)x / width;
    double imag = (double)y / height;
    int iterations = 0;

    while (iterations < max_iterations && (pow(real, 2) + pow(imag, 2)) < 4) {
        double temp_real = real * real - imag * imag + (double)x / width;
        double temp_imag = 2 * real * imag + (double)y / height;
        real = temp_real;
        imag = temp_imag;
        iterations++;
    }

    // Color based on number of iterations
    int color = iterations % 8;

    // Draw pixel
    if (color == 0) {
        printf(" ");
    } else {
        printf("\033[48;5;%dm ", (color - 1) * 31);
    }
}

// Function to generate fractal image
void generate_image(int width, int height, int max_iterations) {
    srand(time(NULL));

    // Generate fractal for each pixel
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            generate_fractal(x, y, width, height, max_iterations);
        }
    }
}

// Main function
int main() {
    int width = WIDTH;
    int height = HEIGHT;
    int max_iterations = MAX_ITERATIONS;

    // Generate fractal image
    generate_image(width, height, max_iterations);

    return 0;
}