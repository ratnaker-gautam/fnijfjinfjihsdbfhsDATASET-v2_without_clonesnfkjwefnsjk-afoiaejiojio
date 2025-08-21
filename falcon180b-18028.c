//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: paranoid
// This is a paranoid style fractal generation program in C
// It generates the Mandelbrot set using the escape time algorithm

#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define MAX_ITERATIONS 1000
#define WIDTH 800
#define HEIGHT 600
#define X_MIN -2.0
#define X_MAX 1.0
#define Y_MIN -1.5
#define Y_MAX 1.5

int is_in_set(double x, double y) {
    complex double z = 0;
    complex double c = x + y * 1i;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        z = z * z + c;
        if (cabs(z) > 2.0) {
            return 0;
        }
    }

    return 1;
}

void draw_fractal(FILE *file, double x_min, double x_max, double y_min, double y_max) {
    double x, y;
    for (y = y_min; y <= y_max; y += (y_max - y_min) / HEIGHT) {
        for (x = x_min; x <= x_max; x += (x_max - x_min) / WIDTH) {
            if (is_in_set(x, y)) {
                fprintf(file, ".");
            } else {
                fprintf(file, " ");
            }
        }
        fprintf(file, "\n");
    }
}

int main() {
    FILE *file = fopen("fractal.txt", "w");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    draw_fractal(file, X_MIN, X_MAX, Y_MIN, Y_MAX);

    fclose(file);

    printf("Fractal generated successfully!\n");

    return 0;
}