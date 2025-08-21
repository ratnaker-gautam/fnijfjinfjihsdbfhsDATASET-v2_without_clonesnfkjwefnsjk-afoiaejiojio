//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// Mandelbrot set
#define WIDTH 1000
#define HEIGHT 1000
#define MAX_ITER 1000

// Julia set
#define JULIA_C -0.70176 - 0.3842i

// Colors
#define BLACK 0
#define WHITE 255

// Function prototypes
void mandelbrot(int *pixels, double xmin, double xmax, double ymin, double ymax);
void julia(int *pixels, double xmin, double xmax, double ymin, double ymax);
void write_ppm(int *pixels, const char *filename);

int main(int argc, char **argv) {
    // Allocate memory for the image
    int *pixels = malloc(WIDTH * HEIGHT * sizeof(int));
    if (pixels == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for the image.\n");
        return EXIT_FAILURE;
    }

    // Generate the fractal
    if (argc == 2 && strcmp(argv[1], "julia") == 0) {
        julia(pixels, -1.5, 1.5, -1.0, 1.0);
    } else {
        mandelbrot(pixels, -2.0, 1.0, -1.5, 1.5);
    }

    // Write the image to a file
    write_ppm(pixels, "fractal.ppm");

    // Free the memory allocated for the image
    free(pixels);

    return EXIT_SUCCESS;
}

void mandelbrot(int *pixels, double xmin, double xmax, double ymin, double ymax) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_re = xmin + (xmax - xmin) * x / WIDTH;
            double c_im = ymin + (ymax - ymin) * y / HEIGHT;
            double z_re = 0.0;
            double z_im = 0.0;
            int iter = 0;
            while (iter < MAX_ITER && z_re * z_re + z_im * z_im < 4.0) {
                double temp = z_re * z_re - z_im * z_im + c_re;
                z_im = 2.0 * z_re * z_im + c_im;
                z_re = temp;
                iter++;
            }
            pixels[y * WIDTH + x] = iter == MAX_ITER ? BLACK : WHITE;
        }
    }
}

void julia(int *pixels, double xmin, double xmax, double ymin, double ymax) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_re = xmin + (xmax - xmin) * x / WIDTH;
            double c_im = ymin + (ymax - ymin) * y / HEIGHT;
            double z_re = c_re;
            double z_im = c_im;
            int iter = 0;
            while (iter < MAX_ITER && z_re * z_re + z_im * z_im < 4.0) {
                double temp = z_re * z_re - z_im * z_im + JULIA_C;
                z_im = 2.0 * z_re * z_im + 0.0;
                z_re = temp;
                iter++;
            }
            pixels[y * WIDTH + x] = iter == MAX_ITER ? BLACK : WHITE;
        }
    }
}

void write_ppm(int *pixels, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file %s for writing.\n", filename);
        return;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fputc(pixels[y * WIDTH + x], fp);
        }
    }

    fclose(fp);
}