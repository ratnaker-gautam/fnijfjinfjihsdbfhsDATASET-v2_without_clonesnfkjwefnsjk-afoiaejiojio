//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

// Function to determine if a point is in the Mandelbrot set
int mandelbrot(double real, double imag) {
    double z_real = real, z_imag = imag;
    int n;
    
    for (n = 0; n < MAX_ITER; n++) {
        if (z_real * z_real + z_imag * z_imag > 4) {
            break;
        }
        double z_real_temp = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2 * z_real * z_imag + imag;
        z_real = z_real_temp;
    }
    
    return n;
}

// Function to generate the Mandelbrot fractal
void generate_fractal() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH; // Scale real part
            double imag = (y - HEIGHT / 2.0) * 2.0 / HEIGHT; // Scale imaginary part

            // Compute the number of iterations
            int n = mandelbrot(real, imag);

            // Print a character based on the number of iterations
            if (n == MAX_ITER) {
                printf("#"); // Belongs to the Mandelbrot set
            } else {
                printf(" "); // Outside the set
            }
        }
        printf("\n"); // New line for the next row
    }
}

int main() {
    // Set the terminal to clear the screen and print the fractal
    system("clear");
    printf("Generating the Mandelbrot Set:\n");
    
    generate_fractal(); // Call the fractal generator
    
    return 0; // End of the program
}