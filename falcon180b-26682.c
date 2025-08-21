//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

void fft(int n, int is, double* a) {
    int i, j, m, is2;
    double w, wpi, wr, wi, t;
    double* v = (double*) malloc(n * sizeof(double));
    double* u = (double*) malloc(n * sizeof(double));

    for (i = 0; i < n; i++) {
        v[i] = a[i];
    }

    for (m = 1; m < n; m *= 2) {
        is2 = is * 2;
        w = cos(2 * M_PI / m);
        wpi = -2 * sin(2 * M_PI / m);
        for (i = 0; i < n; i += m) {
            for (j = 0; j < m / 2; j++) {
                t = v[i + j] + v[i + j + m / 2];
                u[i + j] = t * w - v[i + m / 2] * wpi;
                u[i + j + m / 2] = t * wpi + v[i + m / 2] * w;
            }
        }
        for (i = 0; i < n; i++) {
            v[i] = u[i];
        }
    }

    for (i = 0; i < n; i++) {
        a[i] = v[i] * is;
    }

    free(v);
    free(u);
}

int main() {
    int n, is;
    double* a;

    printf("Enter the number of samples: ");
    scanf("%d", &n);

    a = (double*) malloc(n * sizeof(double));

    printf("Enter the input signal:\n");
    for (int i = 0; i < n; i++) {
        scanf("%lf", &a[i]);
    }

    printf("Enter the scaling factor (1 for forward FFT, -1 for inverse FFT): ");
    scanf("%d", &is);

    fft(n, is, a);

    printf("FFT result:\n");
    for (int i = 0; i < n; i++) {
        printf("%lf\n", a[i]);
    }

    free(a);

    return 0;
}