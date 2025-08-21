//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define ZOOM_FACTOR 0.8

// Function to generate fractal using Mandelbrot set
void mandelbrot_fractal(int x, int y, int max_iterations) {
    int iterations = 0;
    double real = (double)x / WIDTH * 4 - 2;
    double imaginary = (double)y / HEIGHT * 3 - 1.5;

    while (iterations < max_iterations && pow(real, 2) + pow(imaginary, 2) <= 4) {
        double temp_real = pow(real, 2) - pow(imaginary, 2) + (double)x / WIDTH * 4 - 2;
        double temp_imaginary = 2 * real * imaginary + (double)y / HEIGHT * 3 - 1.5;
        real = temp_real;
        imaginary = temp_imaginary;
        iterations++;
    }

    if (iterations == max_iterations) {
        printf("Black");
    } else {
        int color = iterations % 8;
        switch (color) {
            case 0:
                printf("Red");
                break;
            case 1:
                printf("Green");
                break;
            case 2:
                printf("Blue");
                break;
            case 3:
                printf("Cyan");
                break;
            case 4:
                printf("Magenta");
                break;
            case 5:
                printf("Yellow");
                break;
            case 6:
                printf("Orange");
                break;
            case 7:
                printf("Purple");
                break;
            default:
                printf("Black");
        }
    }
}

// Function to zoom in on fractal
void zoom_in(double x, double y, double zoom_factor) {
    double new_x = x * zoom_factor;
    double new_y = y * zoom_factor;

    mandelbrot_fractal((int)new_x, (int)new_y, MAX_ITERATIONS);
}

int main() {
    int x, y;
    double real, imaginary;

    // Initialize fractal
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            real = (double)x / WIDTH * 4 - 2;
            imaginary = (double)y / HEIGHT * 3 - 1.5;
            mandelbrot_fractal(x, y, MAX_ITERATIONS);
        }
    }

    // Zoom in on fractal
    real = (double)WIDTH / 2 - 1;
    imaginary = (double)HEIGHT / 2 - 1.5;

    while (1) {
        printf("Press any key to zoom in...");
        getchar();

        zoom_in(real, imaginary, ZOOM_FACTOR);

        real = (double)WIDTH / 2 - 1;
        imaginary = (double)HEIGHT / 2 - 1.5;
    }

    return 0;
}