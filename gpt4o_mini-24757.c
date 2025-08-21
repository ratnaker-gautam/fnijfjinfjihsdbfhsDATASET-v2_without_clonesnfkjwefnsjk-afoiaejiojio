//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

// Function to compute the Mandelbrot set
int mandelbrot(double real, double imag) {
    double c_real = real;
    double c_imag = imag;
    int n;
    
    for (n = 0; n < MAX_ITER; n++) {
        double r2 = real * real;
        double i2 = imag * imag;
        
        if (r2 + i2 > 4.0) break; // Escape condition
        
        imag = 2.0 * real * imag + c_imag;
        real = r2 - i2 + c_real;
    }
    
    return n;
}

// Function to create an ASCII representation of the Mandelbrot set
void displayFractal() {
    printf("     O' fair Verona, where we lay our scene...\n");
    printf("\nThe star-crossed lovers in a realm of code,\n");
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - 40.0) / 10.0; // Scale x to the complex plane
            double imag = (y - 20.0) / 10.0; // Scale y to the complex plane
            int value = mandelbrot(real, imag);
            
            if (value < MAX_ITER) {
                printf(" ");
            } else {
                printf("#"); // Represents part of the set
            }
        }
        printf("\n");
    }
    
    printf("\n'Tis a world of beauty, in characters confined,\n");
    printf("Yet raw, and untold, like love intertwined...\n");
}

int main() {
    printf("Romeo and Juliet in fractal form:\n\n");
    displayFractal();
    printf("As the lovers dare to dream in shades of light,\n");
    printf("So do we carve this fractal into the night...\n");
    return 0;
}