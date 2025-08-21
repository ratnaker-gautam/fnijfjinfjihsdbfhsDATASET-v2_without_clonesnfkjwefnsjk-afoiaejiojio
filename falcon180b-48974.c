//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

void fractal(int x, int y, int iterations) {
    if (iterations == MAX_ITERATIONS) {
        printf("*");
    } else if (iterations % 2 == 0) {
        printf(" ");
    } else {
        printf("#");
    }
}

int main() {
    FILE *fp;
    int x, y, iterations;

    fp = fopen("fractal.pbm", "wb");

    if (!fp) {
        printf("Error creating file\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            iterations = mandelbrot(x, y);
            fractal(x, y, iterations);
        }
    }

    fclose(fp);

    return 0;
}

int mandelbrot(int x, int y) {
    double real, imag, temp;
    int iterations = 0;

    real = (double)x / WIDTH * 3.0 - 2.0;
    imag = (double)y / HEIGHT * 2.0 - 1.0;

    while (iterations < MAX_ITERATIONS && pow(real, 2.0) + pow(imag, 2.0) <= 4.0) {
        temp = pow(real, 2.0) - pow(imag, 2.0) + (double)x / WIDTH * 3.0;
        imag = 2.0 * real * imag + (double)y / HEIGHT * 2.0;
        real = temp;
        iterations++;
    }

    return iterations;
}