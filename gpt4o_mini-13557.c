//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

void drawMandelbrot() {
    double min_real = -2.0;
    double max_real = 2.0;
    double min_imag = -1.0;
    double max_imag = 1.0;

    double real_factor = (max_real - min_real) / (WIDTH - 1);
    double imag_factor = (max_imag - min_imag) / (HEIGHT - 1);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_real = min_real + x * real_factor;
            double c_imag = min_imag + y * imag_factor;
            double z_real = 0.0;
            double z_imag = 0.0;

            int iteration = 0;
            while (z_real * z_real + z_imag * z_imag < 4.0 && iteration < MAX_ITER) {
                double temp_real = z_real * z_real - z_imag * z_imag + c_real;
                z_imag = 2.0 * z_real * z_imag + c_imag;
                z_real = temp_real;
                iteration++;
            }

            if (iteration < MAX_ITER) {
                // Ascii characters chosen for density visualization
                char ascii_char;
                if (iteration < 10)
                    ascii_char = '*';
                else if (iteration < 40)
                    ascii_char = '+';
                else if (iteration < 100)
                    ascii_char = '.';
                else
                    ascii_char = ' ';
                putchar(ascii_char);
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
}

int main() {
    printf("Mandelbrot Set ASCII Art\n");
    printf("Press Ctrl+C to exit.\n\n");
    while (1) {
        drawMandelbrot();
        sleep(1);  // Optional: Pause to see the output clearly
    }
    return 0;
}