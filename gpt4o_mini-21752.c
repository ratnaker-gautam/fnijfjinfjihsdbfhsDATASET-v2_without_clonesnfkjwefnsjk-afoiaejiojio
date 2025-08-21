//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define MAX_ITER 1000
#define WIDTH 80
#define HEIGHT 40

// Function to calculate the ASCII character based on the number of iterations
char get_char(int iterations) {
    if (iterations == MAX_ITER) return '0';
    else if (iterations >= 750) return '.';
    else if (iterations >= 500) return '*';
    else if (iterations >= 250) return 'o';
    else if (iterations >= 100) return 'O';
    else if (iterations >= 50) return '&';
    else if (iterations >= 10) return '#';
    else return '@';
}

// Function to generate and print the Mandelbrot set
void generate_fractal(double min_re, double max_re, double min_im, double max_im) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            double real = min_re + (x / (double)WIDTH) * (max_re - min_re);
            double imag = min_im + (y / (double)HEIGHT) * (max_im - min_im);
            double complex c = real + imag * I;
            double complex z = 0;
            int iterations = 0;

            while (cabs(z) <= 2 && iterations < MAX_ITER) {
                z = z*z + c;
                iterations++;
            }

            putchar(get_char(iterations));
        }
        putchar('\n');
    }
}

// Main function to run the program
int main() {
    // Define the range for the complex plane
    double min_re = -2.0, max_re = 1.0;
    double min_im = -1.0, max_im = 1.0;

    printf("Mandelbrot Set ASCII Art\n");
    printf("=========================\n\n");
    
    generate_fractal(min_re, max_re, min_im, max_im);
    
    return 0;
}