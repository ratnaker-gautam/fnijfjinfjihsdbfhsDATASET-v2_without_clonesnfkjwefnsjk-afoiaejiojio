//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = x / (double)WIDTH * 3.0 - 2.0;
    double imag = y / (double)HEIGHT * 2.0 - 1.0;

    double real_squared = real * real;
    double imag_squared = imag * imag;

    while (real_squared + imag_squared <= 4.0 && iterations < MAX_ITERATIONS) {
        double temp_real = real_squared - imag_squared + x / (double)WIDTH * 3.0 - 2.0;
        double temp_imag = 2.0 * real * imag + y / (double)HEIGHT * 2.0 - 1.0;

        real = temp_real;
        imag = temp_imag;

        real_squared = real * real;
        imag_squared = imag * imag;

        iterations++;
    }

    return iterations % 8;
}

int main() {
    FILE *fp = fopen("mandelbrot.ppm", "wb");

    if (fp == NULL) {
        printf("Error: Could not create file.\n");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int value = mandelbrot(x, y);

            switch (value) {
                case 0:
                    fprintf(fp, "0,0,0,0\n");
                    break;
                case 1:
                    fprintf(fp, "0,0,0,255\n");
                    break;
                case 2:
                    fprintf(fp, "0,0,255,0\n");
                    break;
                case 3:
                    fprintf(fp, "0,0,255,255\n");
                    break;
                case 4:
                    fprintf(fp, "0,255,0,0\n");
                    break;
                case 5:
                    fprintf(fp, "0,255,0,255\n");
                    break;
                case 6:
                    fprintf(fp, "255,0,0,0\n");
                    break;
                case 7:
                    fprintf(fp, "255,0,0,255\n");
                    break;
            }
        }
    }

    fclose(fp);

    printf("Generated Mandelbrot fractal image.\n");

    return 0;
}