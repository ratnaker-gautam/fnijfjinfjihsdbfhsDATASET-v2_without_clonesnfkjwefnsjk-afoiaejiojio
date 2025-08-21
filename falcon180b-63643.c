//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    double real = 0;
    double imaginary = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && abs(real) + abs(imaginary) <= 2) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal() {
    FILE *fp = fopen("fractal.ppm", "wb");

    if (!fp) {
        printf("Error: Could not create file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (double)x / WIDTH * 3.5 - 2.5;
            double imaginary = (double)y / HEIGHT * 2 - 1;

            int iterations = mandelbrot(real, imaginary);

            if (iterations == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0 ");
            } else {
                int color = (iterations * (255 / MAX_ITERATIONS)) << 16 | (iterations * (255 / MAX_ITERATIONS)) << 8 | iterations * (255 / MAX_ITERATIONS);
                fprintf(fp, "%d %d %d ", color, color, color);
            }
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal();
    printf("Fractal generated successfully!\n");
    return 0;
}