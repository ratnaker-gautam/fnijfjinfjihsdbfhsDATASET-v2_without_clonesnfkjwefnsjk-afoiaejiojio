//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 16

double x[N];
double y[N];

void FFT(int n, double X[], double Y[]) {
    int i, j, k, l;
    double angle, w, wr, wi, temp;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            X[j] = 0.0;
        }
        X[i] = 1.0;
        for (j = 1; j < n; j++) {
            angle = (2 * PI * i * j) / n;
            w = cos(angle) + sin(angle) * 1i;
            wr = cos(angle / 2) - sin(angle / 2) * 1i;
            wi = sin(angle / 2) + cos(angle / 2) * 1i;
            for (k = 0; k < n / 2; k++) {
                temp = X[k] * wr - X[k + n / 2] * wi;
                X[k] = X[k] * wi + X[k + n / 2] * wr;
                X[k + n / 2] = temp;
            }
        }
    }
    for (i = 0; i < n / 2; i++) {
        for (j = 0; j < n; j++) {
            Y[j] = X[2 * j] + X[2 * j + 1] * 1i;
        }
        for (j = 0; j < n; j++) {
            X[j] = Y[j];
        }
    }
}

void main() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = rand() / (RAND_MAX + 1.0);
    }
    FFT(N, x, y);
    printf("Original Signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");
    printf("Frequency Domain:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");
}