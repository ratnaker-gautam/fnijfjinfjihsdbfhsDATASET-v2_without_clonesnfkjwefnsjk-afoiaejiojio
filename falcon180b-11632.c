//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    double real = 0;
    double imag = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && pow(real, 2) + pow(imag, 2) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal(double x_min, double x_max, double y_min, double y_max) {
    FILE *fp = fopen("fractal.pbm", "wb");

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_real = x_min + (x_max - x_min) * x / (WIDTH - 1);
            double c_imag = y_min + (y_max - y_min) * y / (HEIGHT - 1);

            int value = mandelbrot(c_real, c_imag);

            if (value == MAX_ITERATIONS) {
                fprintf(fp, "0,0,0\n");
            } else {
                int gray = value % 8 * 32;
                fprintf(fp, "%d,%d,%d\n", gray, gray, gray);
            }
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal(-2.0, 1.0, -1.5, 1.5);
    return 0;
}