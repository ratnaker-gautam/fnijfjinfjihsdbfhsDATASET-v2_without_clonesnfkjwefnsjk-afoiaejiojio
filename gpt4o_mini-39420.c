//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

void drawFractal(int *image) {
    double min_re = -2.0;
    double max_re = 2.0;
    double min_im = -1.5;
    double max_im = 1.5;

    double re_factor = (max_re - min_re) / (WIDTH - 1);
    double im_factor = (max_im - min_im) / (HEIGHT - 1);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_re = min_re + x * re_factor;
            double c_im = min_im + y * im_factor;
            double z_re = c_re, z_im = c_im;

            int iter;
            for (iter = 0; iter < MAX_ITER; iter++) {
                double z_re2 = z_re * z_re;
                double z_im2 = z_im * z_im;

                if (z_re2 + z_im2 > 4.0) break;

                z_im = 2 * z_re * z_im + c_im;
                z_re = z_re2 - z_im2 + c_re;
            }

            int color = (iter == MAX_ITER) ? 0 : (iter % 256);
            image[y * WIDTH + x] = color;
        }
    }
}

void saveToPPM(const char *filename, int *image) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error saving image.\n");
        return;
    }

    fprintf(file, "P3\n");
    fprintf(file, "%d %d\n", WIDTH, HEIGHT);
    fprintf(file, "255\n");
    
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int color = image[i];
        fprintf(file, "%d %d %d ", color, color, color);
    }

    fclose(file);
}

void createAndSaveFractal(const char *filename) {
    int *image = (int *)malloc(WIDTH * HEIGHT * sizeof(int));
    if (!image) {
        fprintf(stderr, "Memory allocation failed.\n");
        return;
    }

    drawFractal(image);
    saveToPPM(filename, image);
    free(image);
}

int main() {
    const char *filename = "fractal.ppm";
    createAndSaveFractal(filename);
    printf("Fractal generated and saved as '%s'.\n", filename);
    return 0;
}