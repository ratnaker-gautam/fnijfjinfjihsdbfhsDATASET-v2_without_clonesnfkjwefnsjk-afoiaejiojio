//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

#define MAX_ITER 1000

unsigned char palette[MAX_ITER];

void generate_palette() {
    for (int i = 0; i < MAX_ITER; i++) {
        palette[i] = (unsigned char)(255 * (1 - i / (double)MAX_ITER));
    }
}

int mandelbrot(double complex c) {
    double complex z = c;
    for (int i = 0; i < MAX_ITER; i++) {
        z = z * z + c;
        if (cabs(z) > 2) {
            return i;
        }
    }
    return MAX_ITER;
}

void render_fractal(FILE *fp) {
    generate_palette();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double cx = 3.5 * (x - WIDTH / 2) / (0.5 * WIDTH);
            double cy = 2.5 * (y - HEIGHT / 2) / (0.5 * HEIGHT);
            double complex c = cx + cy * I;

            int iter = mandelbrot(c);

            fprintf(fp, "%c", palette[iter]);
        }
        fprintf(fp, "\n");
    }
}

int main() {
    FILE *fp = fopen("mandelbrot.txt", "w");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    render_fractal(fp);

    fclose(fp);

    return EXIT_SUCCESS;
}