//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

// Function to map pixel coordinates to the complex plane
void pixel_to_complex(int x, int y, double *creal, double *cimag) {
    *creal = (x - WIDTH / 2.0) * 4.0 / WIDTH; // Scale to -2 to 2
    *cimag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT; // Scale to -2 to 2
}

// Function to compute the Mandelbrot set
int mandelbrot(double creal, double cimag) {
    double zreal = 0.0;
    double zimag = 0.0;
    int iter = 0;

    while (zreal * zreal + zimag * zimag < 4.0 && iter < MAX_ITER) {
        double zreal_new = zreal * zreal - zimag * zimag + creal;
        zimag = 2.0 * zreal * zimag + cimag;
        zreal = zreal_new;
        iter++;
    }

    return iter;
}

// Function to generate and write the fractal to a PPM file
void generate_fractal(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening output file\n");
        exit(1);
    }

    // PPM file header
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    // Generate fractal
    unsigned char color[3];

    #pragma omp parallel for
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double creal, cimag;
            pixel_to_complex(x, y, &creal, &cimag);
            
            int iter = mandelbrot(creal, cimag);
            // Map iteration count to color
            if (iter == MAX_ITER) {
                color[0] = color[1] = color[2] = 0; // Black for inside
            } else {
                color[0] = (iter % 256); // Red
                color[1] = (iter % 128) * 2; // Green
                color[2] = (iter % 64) * 4; // Blue
            }

            // Write color to file
            fwrite(color, sizeof(unsigned char), 3, fp);
        }
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <output.ppm>\n", argv[0]);
        return 1;
    }

    generate_fractal(argv[1]);
    printf("Fractal generation complete. Output written to %s\n", argv[1]);
    return 0;
}