//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MIN_X -2.5
#define MAX_X 1.5
#define MIN_Y -1.5
#define MAX_Y 1.5
#define DIM 500
int main() {
    int i, j;
    float x, y, c;
    float x_dim, y_dim;
    float max_iter = 100;
    float mandel_max = 2;
    float mandel_min = -2;
    float mandel_epsilon = 0.02;
    float max_mandel_real = MAX_X - MIN_X;
    float max_mandel_imag = MAX_Y - MIN_Y;
    float mandel_dim = max_mandel_real * max_mandel_imag;
    float mandel_real = 0;
    float mandel_imag = 0;
    int mandel_iter = 0;
    for (y_dim = 0; y_dim < DIM; y_dim++) {
        for (x_dim = 0; x_dim < DIM; x_dim++) {
            x = mandel_real + MIN_X;
            y = mandel_imag + MIN_Y;
            c = mandel_real * mandel_imag;
            mandel_iter = 0;
            while (mandel_iter < max_iter && mandel_iter > 0 && abs(c) < mandel_epsilon) {
                mandel_real = mandel_real * mandel_real - mandel_real * x + x;
                mandel_imag = mandel_imag * mandel_imag - mandel_imag * y + y;
                mandel_iter++;
                c = mandel_real * mandel_real + mandel_real * mandel_imag + mandel_imag * mandel_imag;
            }
            if (mandel_iter == max_iter) {
                mandel_iter = max_iter + 1;
            }
            if (mandel_iter == 0 || mandel_iter == max_iter + 1) {
                mandel_real = mandel_real * (x_dim - DIM / 2) / DIM;
                mandel_imag = mandel_imag * (y_dim - DIM / 2) / DIM;
                mandel_real = mandel_real - max_mandel_real / 2;
                mandel_imag = mandel_imag - max_mandel_imag / 2;
                mandel_real = mandel_real / mandel_dim;
                mandel_imag = mandel_imag / mandel_dim;
                mandel_real = mandel_real * (1.5 - mandel_max / mandel_dim) / (1.5 - mandel_min / mandel_dim);
                mandel_imag = mandel_imag * (1.5 - mandel_max / mandel_dim) / (1.5 - mandel_min / mandel_dim);
                mandel_real = mandel_real + MAX_X;
                mandel_imag = mandel_imag + MAX_Y;
            }
            mandel_real = mandel_real * mandel_dim;
            mandel_imag = mandel_imag * mandel_dim;
            if (mandel_real >= mandel_min && mandel_real <= mandel_max && mandel_imag >= mandel_min && mandel_imag <= mandel_max) {
                printf("%d %d %d\n", x_dim, y_dim, mandel_iter);
            }
        }
    }
    return 0;
}