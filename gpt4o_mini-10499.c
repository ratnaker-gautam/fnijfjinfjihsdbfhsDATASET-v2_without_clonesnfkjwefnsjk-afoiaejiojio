//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

void renderMandelbrot() {
    char output[HEIGHT][WIDTH + 1]; // +1 for null terminator
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            output[y][x] = ' '; // Fill with space initially
        }
        output[y][WIDTH] = '\0'; // Null terminate the string
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH; // Scale real part
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT; // Scale imaginary part
            double c_real = real;
            double c_imag = imag;

            int iteration = 0;
            while (iteration < MAX_ITER) {
                double real2 = real * real;
                double imag2 = imag * imag;

                // Check for divergence
                if (real2 + imag2 > 4.0) break;

                imag = 2.0 * real * imag + c_imag; // Update imaginary part
                real = real2 - imag2 + c_real; // Update real part
                iteration++;
            }

            // Choose a character based on the number of iterations
            if (iteration == MAX_ITER) {
                output[y][x] = '#'; // Part of the Mandelbrot set
            } else if (iteration > 0) {
                output[y][x] = '0' + (iteration % 10); // Iteration count visualized
            }
        }
    }

    // Print the generated fractal
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", output[y]);
    }
}

int main() {
    printf("Generating the Mandelbrot set:\n");
    renderMandelbrot();
    printf("\nEnjoy your fractal explorations!\n");
    return 0;
}