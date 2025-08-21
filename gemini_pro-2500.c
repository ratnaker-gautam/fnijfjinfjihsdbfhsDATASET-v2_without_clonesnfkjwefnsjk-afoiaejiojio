//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

int main()
{
    // The fractal is generated in a 2D array of characters.
    char fractal[HEIGHT][WIDTH];

    // The initial conditions for the fractal.
    double c_real = -0.7;
    double c_imag = 0.27015;
    double zoom = 1;

    // The number of iterations for the fractal.
    int iterations = 100;

    // Generate the fractal.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to complex coordinates.
            double z_real = (x - WIDTH / 2) / (0.5 * zoom * WIDTH);
            double z_imag = (y - HEIGHT / 2) / (0.5 * zoom * HEIGHT);

            // Iterate the pixel through the Mandelbrot set.
            int n = 0;
            while (n < iterations && z_real * z_real + z_imag * z_imag < 4) {
                // Calculate the next iteration of the pixel.
                double temp = z_real * z_real - z_imag * z_imag + c_real;
                z_imag = 2 * z_real * z_imag + c_imag;
                z_real = temp;

                // Increment the iteration counter.
                n++;
            }

            // Set the pixel color based on the number of iterations.
            if (n == iterations) {
                fractal[y][x] = ' ';
            } else {
                fractal[y][x] = ".:-=+*#%@"[n % 9];
            }
        }
    }

    // Print the fractal to the terminal.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", fractal[y][x]);
        }
        printf("\n");
    }

    return 0;
}