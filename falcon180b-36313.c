//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define PI (3.14159265358979323846)

void fft(double x[], int n, int isign) {
    int i, j, k, m;
    double w, wr, wi, wpr, wpi, tempr, tempi;
    double *v;

    v = (double *) malloc(N * sizeof(double));

    for (i = 0; i < N; i++) {
        v[i] = 0.0;
    }

    for (i = 0; i < n; i++) {
        v[i] = x[i];
    }

    for (m = 1; m < n; m *= 2) {
        for (i = 0; i < n; i += m * 2) {
            wpr = cos(PI / m);
            wpi = sin(PI / m);
            for (j = 0; j < m / 2; j++) {
                tempr = wpr * v[i + j] - wpi * v[i + j + m / 2];
                tempi = wpi * v[i + j] + wpr * v[i + j + m / 2];
                v[i + j] = v[i + j + m / 2] = v[i + j + m] = v[i + j + m / 2 + m] = 0.0;
                v[i + j + m / 2] += tempr;
                v[i + j + m / 2 + m / 2] += tempi;
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] = v[i];
    }

    free(v);
}

int main(int argc, char *argv[]) {
    int i, n;
    double x[N];

    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * i / N);
    }

    n = N / 2;
    fft(x, n, -1);

    for (i = 0; i < n; i++) {
        printf("%f\n", x[i]);
    }

    return 0;
}