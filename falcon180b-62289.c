//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: configurable
// C Fractal Generation Example Program

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the fractal type
#define FRACTAL_TYPE 1

// Define the fractal parameters
#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THRESHOLD 4.0

// Define the fractal function
void generateFractal(int x, int y, int iterations) {
    double real = x * (3.0 / WIDTH) - 2.0;
    double imag = y * (2.0 / HEIGHT) - 1.0;
    double zx = 0.0;
    double zy = 0.0;
    for (int i = 0; i < iterations; i++) {
        double zx_new = zx*zx - zy*zy + real;
        double zy_new = 2*zx*zy + imag;
        zx = zx_new;
        zy = zy_new;
        if (zx_new*zx_new + zy_new*zy_new > THRESHOLD) {
            break;
        }
    }
    if (iterations == MAX_ITERATIONS) {
        printf("(%d,%d)\n", x, y);
    }
}

// Define the main function
int main(int argc, char *argv[]) {
    printf("Fractal Generation Example Program\n");
    printf("Fractal Type: %d\n", FRACTAL_TYPE);
    printf("Width: %d\n", WIDTH);
    printf("Height: %d\n", HEIGHT);
    printf("Max Iterations: %d\n", MAX_ITERATIONS);
    printf("Threshold: %.2f\n", THRESHOLD);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            generateFractal(x, y, 0);
        }
    }
    return 0;
}

// End of program