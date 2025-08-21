//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define M 32
#define PI 3.14159265358979323846

void fft(int n, double* x, double* y) {
    int i, j, k, m, is, js, l;
    double theta, w, wk, wr, xt, yt;

    for (i = 0; i < n; i++) {
        y[i] = 0.0;
    }

    for (i = 0; i < n; i++) {
        y[i] = x[i];
    }

    for (m = 1; m < n; m *= 2) {
        theta = PI / m;
        w = cos(theta);
        wr = -2.0 * PI / m * sin(theta / 2.0);
        is = 0;
        for (i = 0; i < n; i += m) {
            for (j = 0; j < m / 2; j++) {
                xt = y[i + j];
                yt = y[i + j + m / 2];
                y[i + j] = xt + yt;
                y[i + j + m / 2] = xt - yt;
            }
        }
        for (k = 0; k < m / 2; k++) {
            for (j = 0; j < n; j += m) {
                for (i = 0; i < m; i++) {
                    y[j + i + is] = y[j + i + is] * wr + y[j + i + is + m / 2] * w;
                }
            }
        }
        is += m / 2;
    }
}

int main() {
    int i;
    double x[N], y[N];

    for (i = 0; i < N; i++) {
        x[i] = 0.0;
    }

    x[0] = 1.0;
    x[1] = 2.0;
    x[2] = 3.0;
    x[3] = 4.0;
    x[4] = 5.0;
    x[5] = 6.0;
    x[6] = 7.0;
    x[7] = 8.0;

    fft(N, x, y);

    for (i = 0; i < N; i++) {
        printf("%lf ", y[i]);
    }

    return 0;
}