//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

int mandelbrot(double real, double imag) {
    double z_real = real;
    double z_imag = imag;
    int n;

    for (n = 0; n < MAX_ITER; n++) {
        double z_real2 = z_real * z_real;
        double z_imag2 = z_imag * z_imag;

        if (z_real2 + z_imag2 > 4.0) {
            break;
        }

        z_imag = 2.0 * z_real * z_imag + imag;
        z_real = z_real2 - z_imag2 + real;
    }

    return n;
}

void draw_mandelbrot() {
    char pixel;
    double real, imag;
    double x_factor = 3.5 / (WIDTH - 1);
    double y_factor = 2.0 / (HEIGHT - 1);
    
    printf("\x1b[1;37m"); // Set color to white
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            real = (x * x_factor) - 2.5; // Map pixel x to real part
            imag = (y * -y_factor) + 1.0;  // Map pixel y to imaginary part
            
            int n = mandelbrot(real, imag);
            if (n == MAX_ITER) {
                pixel = '#'; // Inside the Mandelbrot set
            } else {
                pixel = ' '; // Outside the Mandelbrot set
            }
            putchar(pixel);
        }
        putchar('\n'); // New line for each row
    }
    
    printf("\x1b[0m"); // Reset color
}

int main() {
    printf("Mandelbrot Set ASCII Art\n");
    draw_mandelbrot();
    return 0;
}