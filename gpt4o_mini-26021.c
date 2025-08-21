//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80  // Width of the display
#define HEIGHT 40 // Height of the display
#define MAX_ITER 1000 // Maximum iterations to determine membership
#define ZOOM 1.0 // Zoom level for the Mandelbrot set

// Function to check if a point belongs to the Mandelbrot set
int mandelbrot(double real, double imag) {
    double z_real = 0.0;
    double z_imag = 0.0;
    int iterations = 0;

    while (z_real * z_real + z_imag * z_imag < 4.0 && iterations < MAX_ITER) {
        double z_real_temp = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2.0 * z_real * z_imag + imag;
        z_real = z_real_temp;
        iterations++;
    }

    return iterations;
}

// Function to map the Mandelbrot set to ASCII characters
char get_ascii_char(int value) {
    if (value == MAX_ITER) return ' ' ; // Inside the Mandelbrot set
    if (value < MAX_ITER / 25) return '@';
    if (value < MAX_ITER / 20) return '#';
    if (value < MAX_ITER / 15) return '*';
    if (value < MAX_ITER / 10) return '+';
    if (value < MAX_ITER / 5) return '.';
    return ' ';
}

// Function to render the Mandelbrot fractal
void render_mandelbrot() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) / (WIDTH / 4.0 * ZOOM);
            double imag = (y - HEIGHT / 2.0) / (HEIGHT / 4.0 * ZOOM);
            int value = mandelbrot(real, imag);
            putchar(get_ascii_char(value));
        }
        putchar('\n'); // New line at the end of each row
    }
}

int main() {
    printf("Mandelbrot Set Fractal Generation in ASCII\n");
    printf("Zoom level: %.2f\n", ZOOM);
    printf("Max iterations: %d\n", MAX_ITER);
    printf("Rendering the fractal...\n\n");

    // Render the Mandelbrot set
    render_mandelbrot();

    return 0;
}