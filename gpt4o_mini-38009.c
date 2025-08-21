//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

// Function to generate colors based on the number of iterations
void getColor(int iter, unsigned char *r, unsigned char *g, unsigned char *b) {
    if (iter == MAX_ITER) {
        *r = *g = *b = 0; // inside the set
    } else {
        *r = (unsigned char)(255 * iter / MAX_ITER);
        *g = (unsigned char)(255 * (1.0 - (double)iter / MAX_ITER));
        *b = 128;
    }
}

// Function to write PPM file header
void writePPMHeader(FILE *fp) {
    fprintf(fp, "P3\n");
    fprintf(fp, "%d %d\n", WIDTH, HEIGHT);
    fprintf(fp, "255\n");
}

// Function to generate the Mandelbrot set
void generateMandelbrot(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        exit(1);
    }

    writePPMHeader(fp);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            double c_real = real;
            double c_imag = imag;
            int iter;

            for (iter = 0; iter < MAX_ITER; iter++) {
                double temp_real = real * real - imag * imag + c_real;
                double temp_imag = 2.0 * real * imag + c_imag;
                real = temp_real;
                imag = temp_imag;

                // Break if the point has escaped to infinity
                if (real * real + imag * imag > 4.0) {
                    break;
                }
            }

            unsigned char r, g, b;
            getColor(iter, &r, &g, &b);
            fprintf(fp, "%d %d %d ", r, g, b);
        }
        fprintf(fp, "\n"); // End of row
    }

    fclose(fp);
    printf("Mandelbrot fractal has been generated and saved to %s\n", filename);
}

int main(int argc, char *argv[]) {
    const char *outputFile = "mandelbrot.ppm";
    if (argc > 1) {
        outputFile = argv[1]; // Allow user to specify output file
    }

    generateMandelbrot(outputFile);

    return 0;
}