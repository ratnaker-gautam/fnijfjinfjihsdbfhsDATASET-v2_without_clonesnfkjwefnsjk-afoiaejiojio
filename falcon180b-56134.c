//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000
#define COLOR_RED 0xff0000
#define COLOR_GREEN 0x00ff00
#define COLOR_BLUE 0x0000ff

// Function for generating the Mandelbrot fractal
int mandelbrot(int x, int y, double real, double imag) {
    int iterations = 0;
    double cr = real;
    double ci = imag;
    while (iterations < MAX_ITERATIONS && cr * cr + ci * ci < 4) {
        double tr = cr * cr - ci * ci + real;
        ci = 2 * cr * ci + imag;
        cr = tr;
        iterations++;
    }
    return iterations % 8;
}

// Function for generating the Julia fractal
int julia(int x, int y, double real, double imag) {
    int iterations = 0;
    double cr = real;
    double ci = imag;
    while (iterations < MAX_ITERATIONS && cr * cr + ci * ci < 4) {
        double tr = cr * cr - ci * ci + real;
        ci = 2 * cr * ci + imag;
        cr = tr;
        iterations++;
    }
    return iterations % 8;
}

// Function for setting a pixel color
void set_pixel(int x, int y, int color) {
    int index = y * WIDTH + x;
    printf("%c%c%c", (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);
}

// Function for generating the fractal image
void generate_fractal(int fractal_type, double real_min, double real_max, double imag_min, double imag_max) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = real_min + (real_max - real_min) * x / (WIDTH - 1);
            double imag = imag_min + (imag_max - imag_min) * y / (HEIGHT - 1);
            int color;
            if (fractal_type == 1) {
                color = mandelbrot(x, y, real, imag);
            } else {
                color = julia(x, y, real, imag);
            }
            set_pixel(x, y, color);
        }
    }
}

// Main function
int main() {
    generate_fractal(1, -2.0, 1.0, -1.5, 1.5);
    return 0;
}