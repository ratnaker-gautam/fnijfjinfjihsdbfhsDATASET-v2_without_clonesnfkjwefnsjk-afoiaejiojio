//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_ITER 1000

void draw_mandelbrot() {
    int x, y, n;
    double r, i, scale_real, scale_imag;
    scale_real = 3.0 / WIDTH; // real part range -2.0 to 1.0
    scale_imag = 2.0 / HEIGHT; // imaginary part range -1.0 to 1.0

    printf("\nWelcome to the joyful Mandelbrot Fractal Generator!\n");
    printf("Let's create some magic! ✨\n");

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            r = -2.0 + x * scale_real; // Real component
            i = -1.0 + y * scale_imag;  // Imaginary component
            double cr = r;               // Copy of the real part
            double ci = i;               // Copy of the imaginary part
            n = 0;

            // Apply the Mandelbrot iteration
            while (n < MAX_ITER) {
                double r2 = r * r; // r squared
                double i2 = i * i; // i squared

                if (r2 + i2 > 4.0) { // Escape condition
                    break;           // Exit when it escapes
                }
                i = 2 * r * i + ci; // Update imaginary part
                r = r2 - i2 + cr;   // Update real part
                n++;
            }

            // Draw based on the number of iterations
            if (n == MAX_ITER) {
                printf(" "); // Point belongs to the set
            } else {
                printf("."); // Point does not belong, changes based on age
            }
        }
        printf("\n"); // Move to the next line after one row
    }
    printf("\nLively fractal generated! 🌈\n");
}

int main() {
    draw_mandelbrot();
    return 0;
}