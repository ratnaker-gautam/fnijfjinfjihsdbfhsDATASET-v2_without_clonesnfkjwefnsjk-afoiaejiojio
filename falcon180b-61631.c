//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define MAX_COLOR 255

// Function to calculate the Mandelbrot set
int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imag = 0;

    for (int i = 0; i < MAX_ITERATIONS && iterations == 0 && fabs(real) + fabs(imag) <= 2; i++) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;

        if (fabs(real) + fabs(imag) > 2) {
            iterations = i;
        }
    }

    return iterations % MAX_COLOR;
}

// Function to generate the fractal image
void generate_fractal() {
    FILE *fp = fopen("fractal.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR);

    for (int x = 0; x < WIDTH; x++) {
        double real = (x - WIDTH / 2) / (WIDTH / 4) - 2;

        for (int y = 0; y < HEIGHT; y++) {
            double imag = (y - HEIGHT / 2) / (HEIGHT / 2) - 1;

            int color = mandelbrot(real, imag);

            fprintf(fp, "%c%c%c", (char)((color >> 16) & 0xFF), (char)((color >> 8) & 0xFF), (char)(color & 0xFF));
        }
    }

    fclose(fp);
}

// Main function
int main() {
    srand(time(NULL));

    generate_fractal();

    return 0;
}