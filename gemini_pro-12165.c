//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

// Define the complex number data type.
typedef struct {
    double real;
    double imaginary;
} complex;

// Create a complex number with the given real and imaginary parts.
complex create_complex(double real, double imaginary) {
    complex c;
    c.real = real;
    c.imaginary = imaginary;
    return c;
}

// Add two complex numbers.
complex add_complex(complex a, complex b) {
    complex c;
    c.real = a.real + b.real;
    c.imaginary = a.imaginary + b.imaginary;
    return c;
}

// Multiply two complex numbers.
complex multiply_complex(complex a, complex b) {
    complex c;
    c.real = a.real * b.real - a.imaginary * b.imaginary;
    c.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return c;
}

// Calculate the absolute value of a complex number.
double abs_complex(complex c) {
    return sqrt(c.real * c.real + c.imaginary * c.imaginary);
}

// Iterate the Mandelbrot set function z = z^2 + c.
complex mandelbrot_iteration(complex z, complex c) {
    return add_complex(multiply_complex(z, z), c);
}

// Generate a Mandelbrot set fractal image.
void generate_mandelbrot(int width, int height, double xmin, double xmax, double ymin, double ymax, int max_iterations) {
    // Create the image data array.
    int data[width * height];

    // Iterate over each pixel in the image.
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Calculate the complex number corresponding to the pixel.
            complex c = create_complex(xmin + (xmax - xmin) * x / width, ymin + (ymax - ymin) * y / height);

            // Iterate the Mandelbrot set function for the given number of iterations.
            complex z = create_complex(0.0, 0.0);
            int iterations = 0;
            while (iterations < max_iterations && abs_complex(z) < 2.0) {
                z = mandelbrot_iteration(z, c);
                iterations++;
            }

            // Set the pixel color based on the number of iterations.
            data[y * width + x] = iterations;
        }
    }

    // Write the image data to a file.
    FILE *fp = fopen("mandelbrot.pgm", "wb");
    fprintf(fp, "P2\n");
    fprintf(fp, "%d %d\n", width, height);
    fprintf(fp, "255\n");
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            fprintf(fp, "%d ", data[y * width + x]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

// Main function.
int main() {
    // Generate a Mandelbrot set fractal image with a resolution of 1024x768.
    generate_mandelbrot(1024, 768, -2.0, 1.0, -1.5, 1.5, 1000);

    return 0;
}