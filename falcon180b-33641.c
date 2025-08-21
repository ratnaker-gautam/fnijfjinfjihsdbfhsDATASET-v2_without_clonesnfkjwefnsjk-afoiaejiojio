//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define PI 3.14159265358979323846

void fft(double x[], int n, int dir) {
    int i, j, k, m;
    double theta, w, wk, t;
    complex double *z;

    z = (complex double*) malloc(sizeof(complex double) * n);

    for (i = 0; i < n; i++) {
        z[i] = x[i] + I * 0.0;
    }

    for (m = 1; m < n; m *= 2) {
        theta = PI / m;
        w = cos(theta);
        wk = -2.0 * PI / m;

        for (k = 0; k < n / m; k++) {
            for (j = k; j < n / m; j++) {
                t = w * z[j * m + k];
                z[j * m + k] = z[j * m + k] + t;
                z[(j + 1) * m - 1 - k] = z[(j + 1) * m - 1 - k] - t;
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] = creal(z[i]);
    }

    free(z);
}

void main() {
    int i;
    double x[N];

    for (i = 0; i < N; i++) {
        x[i] = sin(2.0 * PI * i / N);
    }

    fft(x, N, 1);

    printf("The original signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }

    printf("\nThe frequency domain signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }
}