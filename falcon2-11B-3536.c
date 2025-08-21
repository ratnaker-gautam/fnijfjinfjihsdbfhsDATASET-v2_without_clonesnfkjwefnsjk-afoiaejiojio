//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000

int main(int argc, char *argv[]) {
    int width = 1024;
    int height = 768;
    float x_min = -2.0;
    float y_min = -1.5;
    float x_max = 1.0;
    float y_max = 1.5;
    float step_x = (x_max - x_min) / width;
    float step_y = (y_max - y_min) / height;
    float c_real, c_imag;
    int i, j;
    int count = 0;

    FILE *f = fopen("mandelbrot.png", "w");
    if (f == NULL) {
        printf("Failed to open output file!\n");
        exit(1);
    }

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            c_real = (float)j * step_x + x_min;
            c_imag = (float)i * step_y + y_min;

            int iter = 0;
            float temp = 0;

            while (iter < MAX_ITERATIONS && temp * temp < 4.0) {
                temp = temp * temp - c_real * c_real - c_imag * c_imag;
                iter++;
            }

            if (iter == MAX_ITERATIONS) {
                count++;
            } else {
                count = 0;
            }

            fwrite(&count, sizeof(int), 1, f);
        }
    }

    fclose(f);

    return 0;
}