//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iter = 0;

    while (iter < MAX_ITER && (real*real + imag*imag) < 4) {
        double temp_real = real*real - imag*imag + x;
        imag = 2*real*imag + y;
        real = temp_real;
        iter++;
    }

    return iter;
}

void draw_mandelbrot(double xmin, double xmax, double ymin, double ymax) {
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        double y_pos = ymax - (double)y / HEIGHT * (ymax - ymin);

        for (int x = 0; x < WIDTH; x++) {
            double x_pos = xmin + (double)x / WIDTH * (xmax - xmin);
            int value = mandelbrot(x_pos, y_pos);

            if (value == MAX_ITER) {
                fprintf(fp, "0 0 0\n");
            } else {
                int red = (int)(255 * value / MAX_ITER);
                int green = (int)(255 * value / MAX_ITER);
                int blue = (int)(255 * value / MAX_ITER);
                fprintf(fp, "%d %d %d\n", red, green, blue);
            }
        }
    }

    fclose(fp);
}

int main() {
    draw_mandelbrot(-2.0, 1.0, -1.5, 1.5);

    return 0;
}