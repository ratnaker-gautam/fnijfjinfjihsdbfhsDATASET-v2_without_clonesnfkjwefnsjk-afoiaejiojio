//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to generate fractal image
void generate_fractal(int width, int height, double xmin, double xmax, double ymin, double ymax, double xres, double yres, int max_iterations) {
    int x, y;
    double real, imag, new_real, new_imag;
    FILE *fp;

    // Open the image file in binary mode
    fp = fopen("fractal.pgm", "wb");

    // Write the header of the image file
    fprintf(fp, "P5\n%d %d\n%d\n", width, height, max_iterations + 1);

    // Loop over each pixel in the image
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            // Convert pixel coordinates to complex numbers
            real = xmin + (x * xres);
            imag = ymin + (y * yres);

            // Initialize the complex numbers
            new_real = real;
            new_imag = imag;

            // Iterate the complex function
            int iterations = 0;
            while (iterations < max_iterations && abs(new_real) + abs(new_imag) < 2) {
                double temp_real = new_real * new_real - new_imag * new_imag + real;
                double temp_imag = 2 * new_real * new_imag + imag;
                new_real = temp_real;
                new_imag = temp_imag;
                iterations++;
            }

            // Write the pixel value to the image file
            fprintf(fp, "%d ", iterations % (max_iterations + 1));
        }
    }

    // Close the image file
    fclose(fp);
}

// Main function
int main() {
    // Set the parameters for the fractal image
    int width = 800;
    int height = 600;
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;
    double xres = (xmax - xmin) / width;
    double yres = (ymax - ymin) / height;
    int max_iterations = 100;

    // Generate the fractal image
    generate_fractal(width, height, xmin, xmax, ymin, ymax, xres, yres, max_iterations);

    return 0;
}