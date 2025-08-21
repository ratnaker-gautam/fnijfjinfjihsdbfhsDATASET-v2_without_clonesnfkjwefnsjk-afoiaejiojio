//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: mathematical
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

// Function to calculate if a point is in the Mandelbrot set
int mandelbrot(double real, double imag) {
    double z_real = real, z_imag = imag;
    int n;
    for (n = 0; n < MAX_ITER; n++) {
        if (z_real * z_real + z_imag * z_imag > 4.0) break;
        double z_real_next = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2 * z_real * z_imag + imag;
        z_real = z_real_next;
    }
    return n;
}

// Function to print the fractal using ASCII characters
void print_fractal() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Map pixel position to the complex plane
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH; 
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;

            // Check the number of iterations
            int n = mandelbrot(real, imag);

            // Use different characters for different iterations
            if (n == MAX_ITER) {
                putchar('#'); // Inside the Mandelbrot set
            } else {
                // Color intensity represented with different characters
                char ascii_char = ' ';
                int intensity = (int)(n * 8.0 / MAX_ITER);
                if (intensity >= 0 && intensity < 8) {
                    ascii_char = " .:-=+*%@#"[intensity];
                }
                putchar(ascii_char);
            }
        }
        putchar('\n'); // New line after each row
    }
}

int main() {
    printf("Mandelbrot Fractal\n");
    printf("ASCII Art Representation:\n");
    print_fractal();
    return 0;
}