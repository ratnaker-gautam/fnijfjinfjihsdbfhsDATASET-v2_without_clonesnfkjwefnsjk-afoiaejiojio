//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_ITER 1000

double x, y, s, d, x_prev, y_prev;
int iter;

void init() {
    x = rand() % 800 + 1;
    y = rand() % 600 + 1;
    s = 0.1;
    d = -2 * PI / log(s);
    x_prev = x;
    y_prev = y;
    iter = 0;
}

void draw_mandelbrot(int x1, int y1, int x2, int y2) {
    int i, j;
    for (i = x1; i <= x2; i++) {
        for (j = y1; j <= y2; j++) {
            double c_real = (i - 400) / 200 * 3.5 - 2.5;
            double c_imag = (j - 300) / 200 * 2 - 1;
            double z_real = 0, z_imag = 0;
            int in_set = 0;
            int iter = 0;
            while (iter < MAX_ITER && in_set == 0 && z_real * z_real + z_imag * z_imag < 4) {
                double z_real_new = z_real * z_real - z_imag * z_imag + c_real;
                double z_imag_new = 2 * z_real * z_imag + c_imag;
                z_real = z_real_new;
                z_imag = z_imag_new;
                iter++;
            }
            if (in_set == 0) {
                if (iter == MAX_ITER) {
                    printf("%.0f,%.0f: black\n", i, j);
                } else {
                    printf("%.0f,%.0f: %d\n", i, j, iter);
                }
            } else {
                printf("%.0f,%.0f: white\n", i, j);
            }
        }
    }
}

void main() {
    init();
    draw_mandelbrot(1, 1, 800, 600);
}