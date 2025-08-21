//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 500

int main() {
    srand(time(NULL));
    int x, y, iterations;
    double c_re, c_im, z_re, z_im;
    double x_min, x_max, y_min, y_max;
    double x_center, y_center;
    double x_scale, y_scale;
    double* pixels = calloc(WIDTH * HEIGHT, sizeof(double));

    x_min = -2.0;
    x_max = 1.0;
    y_min = -1.5;
    y_max = 1.5;
    x_center = -1.0;
    y_center = 0.0;
    x_scale = (x_max - x_min) / WIDTH;
    y_scale = (y_max - y_min) / HEIGHT;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            c_re = x_center + (x * x_scale);
            c_im = y_center + (y * y_scale);
            iterations = 0;
            z_re = 0.0;
            z_im = 0.0;

            while (iterations < MAX_ITERATIONS && z_re * z_re + z_im * z_im < 4.0) {
                double z_re_new = z_re * z_re - z_im * z_im + c_re;
                double z_im_new = 2.0 * z_re * z_im + c_im;
                z_re = z_re_new;
                z_im = z_im_new;
                iterations++;
            }

            if (iterations == MAX_ITERATIONS) {
                pixels[y * WIDTH + x] = 0.0;
            } else {
                pixels[y * WIDTH + x] = iterations / (double)MAX_ITERATIONS;
            }
        }
    }

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%d ", (int)(pixels[y * WIDTH + x] * 255.0));
        }
        printf("\n");
    }

    free(pixels);
    return 0;
}