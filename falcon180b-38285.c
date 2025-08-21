//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define PI 3.1415926535897932384626433832795

void fft(double x[], int n) {
    int i, j, k;
    double w, t;
    complex double z;

    for (i = 0; i < n; i++) {
        z = 0;
        for (j = 0; j < n; j++) {
            z += x[j] * cexp(2 * PI * i * j / n);
        }
        x[i] = creal(z);
    }

    for (k = 1; k <= log2(n); k++) {
        w = -2 * PI / n;
        for (i = 0; i < n / 2; i++) {
            t = cexp(w * i);
            for (j = 0; j < n; j++) {
                z = x[j] * t;
                x[j] = x[j] + x[i + j] * t;
                x[i + j] = z - x[j];
            }
        }
    }
}

int main() {
    int i;
    double x[N], y[N], t;

    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * i / N);
    }

    fft(x, N);

    for (i = 0; i < N; i++) {
        y[i] = x[i] * x[i];
    }

    fft(y, N);

    for (i = 0; i < N; i++) {
        t = sqrt(y[i]);
        y[i] = t * t;
    }

    fft(y, N);

    for (i = 0; i < N; i++) {
        printf("%f\n", y[i]);
    }

    return 0;
}