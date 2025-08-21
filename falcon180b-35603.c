//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imag = 0;

    for (int i = 0; i < MAX_ITERATIONS; ++i) {
        real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;

        if (real * real + imag * imag > 4) {
            break;
        }

        ++iterations;
    }

    return iterations;
}

void generate_fractal(double xmin, double xmax, double ymin, double ymax, char* filename) {
    FILE* fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: Unable to open file '%s'\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = HEIGHT - 1; y >= 0; --y) {
        double y_ = (ymax - ymin) * y / (HEIGHT - 1) + ymin;

        for (int x = 0; x < WIDTH; ++x) {
            double x_ = (xmax - xmin) * x / (WIDTH - 1) + xmin;
            int value = mandelbrot(x_, y_);

            if (value == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0\n");
            } else {
                int r = value % 8;
                int g = (value / 8) % 8;
                int b = (value / 64) % 8;

                fprintf(fp, "%d %d %d\n", r, g, b);
            }
        }
    }

    fclose(fp);
}

int main(int argc, char** argv) {
    if (argc!= 6) {
        printf("Usage: %s <xmin> <xmax> <ymin> <ymax> <output>\n", argv[0]);
        return 1;
    }

    double xmin = atof(argv[1]);
    double xmax = atof(argv[2]);
    double ymin = atof(argv[3]);
    double ymax = atof(argv[4]);
    char* output_filename = argv[5];

    generate_fractal(xmin, xmax, ymin, ymax, output_filename);

    printf("Fractal saved to '%s'\n", output_filename);

    return 0;
}