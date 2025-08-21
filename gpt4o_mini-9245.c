//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h> // For complex number operations
#include <unistd.h> // For using the standard sleep function

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

// Function to compute the Mandelbrot set and return the number of iterations
int mandelbrot(double complex c) {
    double complex z = 0;
    int n;
    
    for (n = 0; n < MAX_ITER; n++) {
        if (cabs(z) > 2.0) break; // Escape condition
        z = z * z + c; // Mandelbrot iteration
    }
    
    return n; // Return the iteration count
}

// Function to visualize and output the fractal to a PPM file
void generate_fractal(const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "Error opening file!\n");
        exit(1);
    }

    fprintf(f, "P3\n"); // PPM format
    fprintf(f, "%d %d\n255\n", WIDTH, HEIGHT); // Width, Height, Max color value

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Mapping pixel position to complex number
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imaginary = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;

            double complex c = real + imaginary * I;
            int n = mandelbrot(c); // Get the iteration count

            // Color based on the number of iterations
            int r = (n % 256); // Red based on iterations
            int g = (n * 5 % 256); // Green based on iterations
            int b = (n * 10 % 256); // Blue based on iterations

            fprintf(f, "%d %d %d ", r, g, b); // Write color to file
        }
        fputc('\n', f); // Newline for each row
    }

    fclose(f);
    printf("Fractal generated and saved to %s\n", filename);
}

// A reflective function that details the program features
void introspection() {
    printf("Initiating the Mandelbrot fractal generator...\n");
    printf("This program explores the beautiful complexity of the Mandelbrot set.\n");
    printf("Utilizing complex numbers, it visualizes iterations elegantly.\n");
    printf("Output format: PPM (Portable PixMap), a simple and widely-supported image format.\n");
    printf("Adjust WIDTH and HEIGHT constants to change the resolution of the fractal.\n");
    printf("Max iterations for determining escape: %d.\n\n", MAX_ITER);
}

int main() {
    introspection(); // Call to the introspection function

    // Define filename for the output PPM image
    const char *filename = "mandelbrot.ppm";

    // Generate the fractal and save to file
    generate_fractal(filename);

    sleep(1); // Pause for a second
    printf("Done! Check the generated PPM file to see the fractal.\n");

    return 0; // Exit code
}