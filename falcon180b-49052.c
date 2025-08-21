//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: lively
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 800

int main() {
    srand(time(NULL));
    int max_iterations = 1000;
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;
    double x, y;
    int iter;

    printf("Welcome to the Mandelbrot Set!\n");
    printf("Press any key to generate the fractal...\n");
    getchar();

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            x = (xmin + (xmax - xmin) * j) / WIDTH;
            y = (ymin + (ymax - ymin) * i) / HEIGHT;
            iter = mandelbrot_escape_time(x, y, max_iterations);
            if (iter == max_iterations) {
                printf(".");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }

    return 0;
}

int mandelbrot_escape_time(double x, double y, int max_iterations) {
    double real = 0.0;
    double imag = 0.0;
    int iter = 0;

    while (iter < max_iterations && abs(real) + abs(imag) < 2.0) {
        double temp_real = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp_real;
        ++iter;
    }

    return iter;
}