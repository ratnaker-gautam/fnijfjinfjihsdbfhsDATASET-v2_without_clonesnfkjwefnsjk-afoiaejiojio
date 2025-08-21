//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

// Function to determine if a point is in the Mandelbrot set
int mandelbrot(double real, double imag) {
    double z_real = 0.0;
    double z_imag = 0.0;
    int iter;
    
    for (iter = 0; iter < MAX_ITER; iter++) {
        double z_real2 = z_real * z_real;
        double z_imag2 = z_imag * z_imag;

        if (z_real2 + z_imag2 > 4.0) {
            break; // Outside the set
        }

        z_imag = 2.0 * z_real * z_imag + imag;
        z_real = z_real2 - z_imag2 + real;
    }
    
    return iter;
}

void draw_mandelbrot() {
    double real_min = -2.0;
    double real_max = 2.0;
    double imag_min = -1.0;
    double imag_max = 1.0;

    // Calculate real and imaginary step sizes
    double real_step = (real_max - real_min) / WIDTH;
    double imag_step = (imag_max - imag_min) / HEIGHT;

    // Loop over each pixel
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = real_min + x * real_step;
            double imag = imag_max - y * imag_step;

            int iter_count = mandelbrot(real, imag);

            // Print characters based on iter_count
            if (iter_count == MAX_ITER) {
                printf("#");
            } else {
                // Use different characters for different iterations
                char shades[] = " .:-=+*%@#";
                printf("%c", shades[iter_count % (sizeof(shades) - 1)]);
            }
        }
        printf("\n"); // Newline after each row
    }
}

int main() {
    printf("Mandelbrot Set Fractal:\n");
    draw_mandelbrot();
    
    return 0;
}