//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

void generateFractal(double minRe, double maxRe, double minIm, double maxIm, const char *filename) {
    unsigned char *image = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (!image) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    double reFactor = (maxRe - minRe) / (WIDTH - 1);
    double imFactor = (maxIm - minIm) / (HEIGHT - 1);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double cRe = minRe + x * reFactor;
            double cIm = minIm + y * imFactor;
            double complex z = 0;
            int n;

            for (n = 0; n < MAX_ITER; n++) {
                if (cabs(z) > 2.0) break;
                z = z*z + (cRe + cIm * I);
            }

            int color = (int)(255.0 * n / MAX_ITER);
            image[(y * WIDTH + x) * 3 + 0] = color; // Red
            image[(y * WIDTH + x) * 3 + 1] = 0;     // Green
            image[(y * WIDTH + x) * 3 + 2] = (255 - color); // Blue
        }
    }

    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Error opening file for writing!\n");
        free(image);
        exit(EXIT_FAILURE);
    }

    fprintf(f, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, f);
    fclose(f);
    free(image);
}

int main() {
    double minRe = -2.0;
    double maxRe = 1.0;
    double minIm = -1.5;
    double maxIm = 1.5;

    printf("Generating fractal image...\n");
    generateFractal(minRe, maxRe, minIm, maxIm, "fractal.ppm");
    printf("Fractal image generated: fractal.ppm\n");

    return 0;
}