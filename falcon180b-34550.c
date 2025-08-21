//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0, imaginary = 0;
    double tempReal, tempImaginary;

    for (int i = 0; i < MAX_ITERATIONS; ++i) {
        tempReal = real * real - imaginary * imaginary + x;
        tempImaginary = 2 * real * imaginary + y;
        real = tempReal;
        imaginary = tempImaginary;

        if (real * real + imaginary * imaginary > 4) {
            break;
        }

        ++iterations;
    }

    return iterations % 8;
}

void generateFractal(int x, int y, int width, int height, FILE *fp) {
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            int value = mandelbrot(x + j, y + i);

            if (value == 0) {
                fprintf(fp, "  ");
            } else if (value == 1) {
                fprintf(fp, ". ");
            } else if (value == 2) {
                fprintf(fp, " : ");
            } else if (value == 3) {
                fprintf(fp, " ; ");
            } else if (value == 4) {
                fprintf(fp, ", ");
            } else if (value == 5) {
                fprintf(fp, ". ");
            } else if (value == 6) {
                fprintf(fp, "'");
            } else {
                fprintf(fp, ". ");
            }
        }

        fprintf(fp, "\n");
    }
}

int main() {
    FILE *fp = fopen("mandelbrot.txt", "w");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    generateFractal(0, 0, WIDTH, HEIGHT, fp);

    fclose(fp);

    printf("Fractal generated successfully!\n");

    return 0;
}