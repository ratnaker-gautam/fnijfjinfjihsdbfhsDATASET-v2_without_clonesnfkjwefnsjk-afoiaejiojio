//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

// Function to generate fractal image
void generate_fractal(int x, int y, int width, int height, int max_iterations) {
    int real = x;
    int imag = y;
    int iterations = 0;

    while (iterations < max_iterations && (real * real + imag * imag) < 4) {
        int new_real = real * real - imag * imag + x;
        int new_imag = 2 * real * imag + y;

        real = new_real;
        imag = new_imag;
        iterations++;
    }

    if (iterations == max_iterations) {
        printf("Color: black\n");
    } else {
        int color = iterations % 8;
        printf("Color: %d\n", color);
    }
}

int main(void) {
    FILE *fp = fopen("fractal.ppm", "w");

    if (fp == NULL) {
        printf("Error: Could not create file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_ITERATIONS);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            generate_fractal(x, y, WIDTH, HEIGHT, MAX_ITERATIONS);
        }
    }

    fclose(fp);

    return 0;
}