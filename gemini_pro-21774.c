//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double real;
    double imag;
} complex_number;

complex_number add_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

complex_number multiply_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

int main() {
    // Initialize the output image
    unsigned char image[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x] = 0;
        }
    }

    // Set the fractal parameters
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;
    int max_iterations = 100;

    // Iterate over each pixel in the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to complex coordinates
            complex_number c;
            c.real = xmin + (xmax - xmin) * x / WIDTH;
            c.imag = ymin + (ymax - ymin) * y / HEIGHT;

            // Initialize the complex number z
            complex_number z;
            z.real = 0.0;
            z.imag = 0.0;

            // Iterate the complex number z
            int iterations = 0;
            while (iterations < max_iterations && z.real * z.real + z.imag * z.imag <= 4.0) {
                z = add_complex(multiply_complex(z, z), c);
                iterations++;
            }

            // Set the pixel color based on the number of iterations
            if (iterations == max_iterations) {
                image[y][x] = 0;
            } else {
                image[y][x] = 255 * iterations / max_iterations;
            }
        }
    }

    // Write the output image to a file
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, sizeof(image), 1, fp);
    fclose(fp);

    return 0;
}