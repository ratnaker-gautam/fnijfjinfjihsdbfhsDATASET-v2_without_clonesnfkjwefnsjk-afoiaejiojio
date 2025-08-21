//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1024

void FFT(double x[], int n) {
    int i, j, k, l, m;
    double w, wk, wkr, theta;
    double *v, *u;

    v = (double*)malloc(n*sizeof(double));
    u = (double*)malloc(n*sizeof(double));

    for (i = 0; i < n; i++) {
        v[i] = 0.0;
        u[i] = 0.0;
    }

    for (i = 0; i < n; i++) {
        v[i] = x[i];
    }

    for (m = 1; m < n; m *= 2) {
        theta = PI / m;
        wkr = cos(theta);
        wk = sin(theta);
        for (j = 0; j < n; j += m) {
            for (k = 0; k < m/2; k++) {
                w = wkr * v[j+k] - wk * v[j+m-1-k];
                u[j+k] = w + u[j+k];
                u[j+m-1-k] = w - u[j+m-1-k];
            }
        }
        for (l = 0; l < n; l += m) {
            for (k = 0; k < m/2; k++) {
                v[l+k] = u[l+k] + v[l+k];
                v[l+m-1-k] = u[l+m-1-k] - v[l+m-1-k];
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] = v[i];
    }

    free(v);
    free(u);
}

int main() {
    int i;
    double x[N];

    for (i = 0; i < N; i++) {
        x[i] = 0.0;
    }

    x[0] = 1.0;

    FFT(x, N);

    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }

    return 0;
}