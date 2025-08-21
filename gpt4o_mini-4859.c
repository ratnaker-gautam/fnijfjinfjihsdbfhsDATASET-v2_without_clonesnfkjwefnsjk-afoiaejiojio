//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// Function to determine the Mandelbrot set
int mandelbrot(double complex c, int max_iter) {
    double complex z = 0.0 + 0.0 * I;
    int n;
    for (n = 0; n < max_iter; n++) {
        if (cabs(z) > 2) {
            break;
        }
        z = z * z + c;
    }
    return n;
}

// Function to generate and display the Mandelbrot fractal
void display_mandelbrot(int width, int height, int max_iter) {
    // Loop through each pixel of the output
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Map pixel coordinate to complex number
            double real = (double)x / width * 4.0 - 2.0; // Ranges from -2 to 2
            double imag = (double)y / height * 4.0 - 2.0; // Ranges from -2 to 2
            double complex c = real + imag * I;

            // Get the number of iterations before escaping
            int n = mandelbrot(c, max_iter);
            
            // Choose a character based on the number of iterations
            char to_print;
            if (n == max_iter) {
                to_print = '#'; // Inside the Mandelbrot set
            } else {
                to_print = ' '; // Outside the Mandelbrot set
            }
            putchar(to_print);
        }
        putchar('\n'); // New line for the next row
    }
}

int main() {
    // Set the dimensions of the output
    int width = 80;    // Width of the fractal
    int height = 40;   // Height of the fractal
    int max_iter = 100; // Maximum iterations for determining escape

    printf("Generating Mandelbrot Set:\n");
    display_mandelbrot(width, height, max_iter);
    
    return 0;
}