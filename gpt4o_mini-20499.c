//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

// Function to determine if a point is in the Mandelbrot set
int mandelbrot(double real, double imag) {
    double z_real = 0;
    double z_imag = 0;
    int n;

    for (n = 0; n < MAX_ITER; n++) {
        double z_real2 = z_real * z_real;
        double z_imag2 = z_imag * z_imag;

        // Check if the magnitude is greater than 2
        if (z_real2 + z_imag2 > 4.0) {
            break;
        }

        // z = z^2 + c
        z_imag = 2 * z_real * z_imag + imag;
        z_real = z_real2 - z_imag2 + real;
    }
    return n;
}

// Function to draw the Mandelbrot set
void draw_mandelbrot(double min_real, double max_real, double min_imag, double max_imag) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = min_real + (x / (double)WIDTH) * (max_real - min_real);
            double imag = min_imag + (y / (double)HEIGHT) * (max_imag - min_imag);
            int iterations = mandelbrot(real, imag);
            
            // Map the number of iterations to a character
            char symbol;
            if (iterations == MAX_ITER) {
                symbol = '#'; // Part of the Mandelbrot set
            } else {
                symbol = ' '; // Not a part of the Mandelbrot set
            }
            
            // Print the symbol without line breaks
            printf("%c", symbol);
        }
        // New line after each row
        printf("\n");
    }
}

int main() {
    printf("Welcome to the Mandelbrot Fractal Generator!\n");
    printf("Generating the Mandelbrot set...\n");
    
    // Set the ranges for the Mandelbrot set
    double min_real = -2.0;
    double max_real = 1.0;
    double min_imag = -1.0;
    double max_imag = 1.0;

    // Draw the Mandelbrot set
    draw_mandelbrot(min_real, max_real, min_imag, max_imag);
    
    printf("\nEnjoy the fractal! Press Ctrl+C to exit.\n");

    while (1) {
        // Keep the program running to admire the fractal
        sleep(1);
    }

    return 0;
}