//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: thoughtful
// A Fractal Rendering Journey in C

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Complex number representation
typedef struct Complex {
    double real;
    double imag;
} Complex;

// Initialize a complex number
Complex com_init(double real, double imag) {
    Complex c;
    c.real = real;
    c.imag = imag;
    return c;
}

// Complex number addition
Complex com_add(Complex a, Complex b) {
    Complex c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

// Complex number multiplication
Complex com_mul(Complex a, Complex b) {
    Complex c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

// Mandelbrot set iteration
int mandelbrot(Complex z, int max_iter) {
    int iter = 0;
    while (iter < max_iter && fabs(z.real) < 2 && fabs(z.imag) < 2) {
        z = com_add(com_mul(z, z), z);
        iter++;
    }
    return iter;
}

// Render the fractal to a text file
void render_fractal(int width, int height, double min_x, double max_x, double min_y, double max_y, int max_iter) {
    FILE *fp = fopen("fractal.txt", "w");
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Complex c = com_init(min_x + (max_x - min_x) * x / width,
                                min_y + (max_y - min_y) * y / height);
            int iter = mandelbrot(c, max_iter);
            fprintf(fp, "%c", iter < max_iter ? '*' : ' ');
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

int main() {
    // Define the fractal parameters
    int width = 800;
    int height = 600;
    double min_x = -2.0;
    double max_x = 1.0;
    double min_y = -1.5;
    double max_y = 1.5;
    int max_iter = 100;

    // Render the fractal
    render_fractal(width, height, min_x, max_x, min_y, max_y, max_iter);

    return 0;
}