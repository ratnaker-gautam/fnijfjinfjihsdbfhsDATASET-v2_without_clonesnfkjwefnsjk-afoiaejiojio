//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define MAX_ITERATIONS 1000

typedef struct {
    double real;
    double imaginary;
} Complex;

Complex add(Complex a, Complex b) {
    Complex result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

Complex multiply(Complex a, Complex b) {
    Complex result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

int main() {
    int width = 800;
    int height = 600;
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;
    int iterations = 1000;

    // Create a bitmap file header.
    FILE *fp = fopen("fractal.bmp", "wb");
    fprintf(fp, "BM%c%c%c%c%c%c%c%c%c%c", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    int filesize = 14 + 40 + width * height * 3;
    fprintf(fp, "%c%c%c%c", filesize & 0xFF, (filesize >> 8) & 0xFF, (filesize >> 16) & 0xFF, (filesize >> 24) & 0xFF);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(fp, "%c%c%c%c", 54, 0, 0, 0);

    // Create a bitmap info header.
    fprintf(fp, "%c%c%c%c", 40, 0, 0, 0);
    fprintf(fp, "%c%c%c%c", width & 0xFF, (width >> 8) & 0xFF, (width >> 16) & 0xFF, (width >> 24) & 0xFF);
    fprintf(fp, "%c%c%c%c", height & 0xFF, (height >> 8) & 0xFF, (height >> 16) & 0xFF, (height >> 24) & 0xFF);
    fprintf(fp, "%c%c", 1, 0);
    fprintf(fp, "%c%c", 24, 0);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0);

    // Iterate over each pixel in the bitmap.
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Calculate the corresponding complex number.
            Complex c;
            c.real = xmin + (xmax - xmin) * x / width;
            c.imaginary = ymin + (ymax - ymin) * y / height;

            // Initialize the complex number z.
            Complex z;
            z.real = 0.0;
            z.imaginary = 0.0;

            // Iterate z = z^2 + c until z escapes the Mandelbrot set or the maximum number of iterations is reached.
            int iteration = 0;
            while (iteration < iterations && z.real * z.real + z.imaginary * z.imaginary < 4.0) {
                z = add(multiply(z, z), c);
                iteration++;
            }

            // Write the pixel to the bitmap file.
            if (iteration == iterations) {
                fprintf(fp, "%c%c%c", 0, 0, 0);
            } else {
                int color = 255 * iteration / iterations;
                fprintf(fp, "%c%c%c", color, color, color);
            }
        }
    }

    // Close the bitmap file.
    fclose(fp);

    return 0;
}