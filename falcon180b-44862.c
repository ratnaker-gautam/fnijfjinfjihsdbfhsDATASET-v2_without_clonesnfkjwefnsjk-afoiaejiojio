//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int main() {
    int x, y;
    double c_real, c_imag;
    int iterations;
    FILE *fp;

    // Open the output file
    fp = fopen("mandelbrot.png", "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    // Write the PNG header
    fprintf(fp, "<?xml version=\"1.0\" standalone=\"no\"?>\n");
    fprintf(fp, "<!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\"\n");
    fprintf(fp, "\"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\">\n");
    fprintf(fp, "<svg width=\"%d\" height=\"%d\" version=\"1.1\" ", WIDTH, HEIGHT);
    fprintf(fp, "xmlns=\"http://www.w3.org/2000/svg\">\n");

    // Iterate over each pixel
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            // Convert pixel coordinates to complex numbers
            c_real = (double)x / WIDTH * 3.0 - 2.0;
            c_imag = (double)y / HEIGHT * 2.0 - 1.0;

            // Initialize the number of iterations to zero
            iterations = 0;

            // Perform the Mandelbrot iteration
            while (iterations < MAX_ITERATIONS && pow(c_real, 2) + pow(c_imag, 2) < 4.0) {
                double temp_real = pow(c_real, 2) - pow(c_imag, 2) + c_real;
                c_imag = 2.0 * c_real * c_imag + c_imag;
                c_real = temp_real;
                iterations++;
            }

            // Write the pixel color
            fprintf(fp, "<rect x=\"%d\" y=\"%d\" width=\"1\" height=\"1\" fill=\"rgb(%d,%d,%d)\"/>\n", x, y, iterations % 8, iterations % 8, iterations % 8);
        }
    }

    // Write the closing tags
    fprintf(fp, "</svg>");

    // Close the output file
    fclose(fp);

    return 0;
}