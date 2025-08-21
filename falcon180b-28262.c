//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: visionary
#include <stdio.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    double real = 0;
    double imaginary = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && pow(real, 2) + pow(imaginary, 2) < 4) {
        double tempReal = pow(real, 2) - pow(imaginary, 2) + x;
        imaginary = 2 * real * imaginary + y;
        real = tempReal;
        iterations++;
    }

    return iterations;
}

void generateFractal() {
    FILE *fp = fopen("fractal.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (double)x / WIDTH * 3.5 - 2.5;
            double imaginary = (double)y / HEIGHT * 2 - 1;

            int iterations = mandelbrot(real, imaginary);

            if (iterations == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0\n");
            } else {
                int color = (iterations % 8) * 32;
                fprintf(fp, "%d %d %d\n", color, color, color);
            }
        }
    }

    fclose(fp);
}

int main() {
    generateFractal();

    return 0;
}