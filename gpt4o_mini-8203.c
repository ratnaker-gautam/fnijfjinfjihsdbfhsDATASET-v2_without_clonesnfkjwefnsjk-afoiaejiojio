//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_ITER 1000

void generate_mandelbrot(double min_real, double max_real, double min_imag, double max_imag) {
    double real_factor = (max_real - min_real) / WIDTH;
    double imag_factor = (max_imag - min_imag) / HEIGHT;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real_part = min_real + x * real_factor;
            double imag_part = max_imag - y * imag_factor;
            double c_real = real_part;
            double c_imag = imag_part;
            
            int iter;
            double z_real = 0.0, z_imag = 0.0;
            for (iter = 0; iter < MAX_ITER; iter++) {
                double z_real2 = z_real * z_real;
                double z_imag2 = z_imag * z_imag;

                if (z_real2 + z_imag2 > 4.0) break;

                z_imag = 2 * z_real * z_imag + c_imag;
                z_real = z_real2 - z_imag2 + c_real;
            }

            // Choose color characters based on iterations
            if (iter == MAX_ITER) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    double min_real = -2.0;
    double max_real = 1.0;
    double min_imag = -1.0;
    double max_imag = 1.0;

    printf("Generating Mandelbrot Fractal:\n");
    generate_mandelbrot(min_real, max_real, min_imag, max_imag);

    return 0;
}