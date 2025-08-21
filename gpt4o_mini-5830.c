//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define the size of the fractal area
#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

// Function to check if a point belongs to the Mandelbrot set
int mandelbrot(double real, double imag) {
    double z_real = 0, z_imag = 0;
    int iteration = 0;
    while (z_real * z_real + z_imag * z_imag <= 4.0 && iteration < MAX_ITER) {
        double z_real_temp = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2 * z_real * z_imag + imag;
        z_real = z_real_temp;
        iteration++;
    }
    return iteration;
}

// Function to map coordinates to the Mandelbrot set
void generate_fractal() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real_part = (x - WIDTH / 2.0) * 4.0 / WIDTH; // Scale the x-coordinate
            double imag_part = (y - HEIGHT / 2.0) * 4.0 / HEIGHT; // Scale the y-coordinate
            int value = mandelbrot(real_part, imag_part); // Get the iteration count

            // Map the value to a character
            if (value == MAX_ITER) {
                putchar('#'); // Point in the set
            } else {
                putchar(' '); // Point outside the set
            }
        }
        putchar('\n'); // New line after each row
    }
}

// Main function to initiate the program
int main() {
    printf("Mandelbrot Set Fractal Generation\n");
    printf("Press Ctrl+C to exit.\n\n");
    while (1) {
        generate_fractal(); // Generate the fractal repeatedly
        usleep(500000); // Sleep for half a second to visualize changes
        printf("\033[H\033[J"); // Clear the screen for the next generation
    }
    return 0;
}