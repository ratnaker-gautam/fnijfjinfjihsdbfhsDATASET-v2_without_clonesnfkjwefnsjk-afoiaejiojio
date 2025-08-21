//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0;
    double imag = 0;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        real = pow(real, 2) - pow(imag, 2) + x;
        imag = 2 * real * imag + y;

        if (pow(real, 2) + pow(imag, 2) > 4) {
            break;
        }

        iterations++;
    }

    return iterations;
}

void print_fractal(int width, int height, double x_min, double x_max, double y_min, double y_max) {
    FILE *fp = fopen("fractal.pbm", "wb");
    if (fp == NULL) {
        printf("Error creating file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double real = x_min + (x_max - x_min) * x / (width - 1);
            double imag = y_min + (y_max - y_min) * y / (height - 1);

            int iterations = mandelbrot(real, imag);
            int value = iterations % 8;

            fprintf(fp, "%c", value + '0');
        }
    }

    fclose(fp);
}

int main() {
    int width, height;
    double x_min, x_max, y_min, y_max;

    printf("Enter the width and height of the image: ");
    scanf("%d %d", &width, &height);

    printf("Enter the coordinates of the left bottom corner: ");
    scanf("%lf %lf", &x_min, &y_min);

    printf("Enter the coordinates of the right top corner: ");
    scanf("%lf %lf", &x_max, &y_max);

    print_fractal(width, height, x_min, x_max, y_min, y_max);

    printf("Fractal image saved as fractal.pbm\n");

    return 0;
}