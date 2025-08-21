//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define M 2048
#define DFT_SIZE (N/2)

void dft(double x[], double y[]) {
    int n, k, m, istep, i;
    double w, wk, wr, theta;
    double *xk, *yk;

    w = 2.0 * M_PI / N;
    theta = w * 0.5;
    istep = 1;
    for (k = 0; k < DFT_SIZE; k++) {
        wk = w * k;
        wr = cos(wk);
        wk = sin(wk);
        for (m = 0; m < N; m += istep) {
            xk = &x[m];
            yk = &y[m];
            for (n = 0; n < N; n += istep) {
                xk[n] *= wr;
                yk[n] *= wk;
            }
        }
        istep *= 2;
    }
}

void idft(double x[], double y[]) {
    int n, k, m, istep, i;
    double w, wk, wr, theta;
    double *xk, *yk;

    w = 2.0 * M_PI / N;
    theta = w * 0.5;
    istep = 1;
    for (k = 0; k < DFT_SIZE; k++) {
        wk = w * k;
        wr = cos(wk);
        wk = sin(wk);
        for (m = 0; m < N; m += istep) {
            xk = &x[m];
            yk = &y[m];
            for (n = 0; n < N; n += istep) {
                yk[n] += xk[n] * wr;
                xk[n] += yk[n] * wk;
            }
        }
        istep *= 2;
    }
}

int main() {
    double x[N], y[N];
    int i;

    for (i = 0; i < N; i++) {
        x[i] = sin(2.0 * M_PI * i / N);
        y[i] = 0.0;
    }

    dft(x, y);

    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }

    idft(x, y);

    for (i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }

    return 0;
}