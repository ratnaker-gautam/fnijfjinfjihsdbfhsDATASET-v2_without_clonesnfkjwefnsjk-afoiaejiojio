//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

int mandelbrot(int x, int y) {
    double real = (double)x / WIDTH * 3.0 - 2.0;
    double imag = (double)y / HEIGHT * 2.0 - 1.0;
    double zx = 0.0, zy = 0.0;
    int iterations = 0;

    while (zx * zx + zy * zy <= 4.0 && iterations < MAX_ITER) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations;
}

void generate_fractal() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int iterations = mandelbrot(x, y);
            int color = rand() % 8;

            switch (color) {
                case 0:
                    printf("#000000");
                    break;
                case 1:
                    printf("#FF0000");
                    break;
                case 2:
                    printf("#00FF00");
                    break;
                case 3:
                    printf("#FFFF00");
                    break;
                case 4:
                    printf("#0000FF");
                    break;
                case 5:
                    printf("#FF00FF");
                    break;
                case 6:
                    printf("#00FFFF");
                    break;
                case 7:
                    printf("#FFFFFF");
                    break;
            }
        }
    }
}

int main() {
    generate_fractal();
    return 0;
}