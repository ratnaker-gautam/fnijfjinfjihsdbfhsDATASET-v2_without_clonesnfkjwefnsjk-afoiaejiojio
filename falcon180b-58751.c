//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int main() {
    int i, j, iterations;
    double x, y, real, imag;
    double c_re = -0.70176;
    double c_im = 0.3842;

    FILE *fp = fopen("fractal.ppm", "wb");
    if (fp == NULL) {
        printf("Error: Could not create fractal.ppm\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            x = (double)j / WIDTH * 3.0 - 2.0;
            y = (double)i / HEIGHT * 2.0 - 1.0;

            real = imag = 0.0;

            for (iterations = 0; iterations < MAX_ITERATIONS; iterations++) {
                real = x * x - y * y + c_re;
                imag = 2.0 * x * y + c_im;

                if (real * real + imag * imag > 4.0) {
                    break;
                }

                x = real;
                y = imag;
            }

            if (iterations == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0\n");
            } else {
                fprintf(fp, "%d %d %d\n", iterations % 8, iterations % 16, iterations % 32);
            }
        }
    }

    fclose(fp);

    printf("Fractal image saved as fractal.ppm\n");

    return 0;
}