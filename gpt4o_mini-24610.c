//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_ITER 1000

void printUsage() {
    printf("Usage: mandelbrot\n");
    printf("This program generates ASCII representation of the Mandelbrot Set.\n");
}

int mandelbrot(double real, double imag) {
    double r = 0, i = 0;
    int iteration = 0;

    while ((r * r + i * i <= 4) && (iteration < MAX_ITER)) {
        double temp = r * r - i * i + real;
        i = 2 * r * i + imag;
        r = temp;
        iteration++;
    }

    return iteration;
}

void drawMandelbrot(int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double real = (x - width / 2.0) * 4.0 / width;
            double imag = (y - height / 2.0) * 4.0 / height;

            int iterations = mandelbrot(real, imag);

            if (iterations == MAX_ITER) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 1) {
        printUsage();
        return 1;
    }

    drawMandelbrot(WIDTH, HEIGHT);
    return 0;
}