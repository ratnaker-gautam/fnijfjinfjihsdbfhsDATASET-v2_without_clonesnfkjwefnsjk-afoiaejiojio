//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159

void fft(double x[], int n, int dir) {
    int i, j, k, m, is, it, ir;
    double w, wr, wi, tr, ti;

    if (n == 1) {
        return;
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            x[i * n + j] = 0;
        }
    }

    for (i = 0; i < n; i++) {
        x[i * n + i] = 1;
    }

    for (m = 1; m < n; m *= 2) {
        for (i = 0; i < n; i += 2 * m) {
            for (j = 0; j < m; j++) {
                for (k = 0; k < n; k += 2 * m) {
                    tr = x[i + j * n];
                    ti = x[i + 1 + j * n];
                    x[i + j * n] = tr + x[k + j * n];
                    x[i + 1 + j * n] = ti - x[k + j * n];
                }
            }
        }
    }

    if (dir == -1) {
        for (i = 0; i < n; i++) {
            x[i * n + i] /= n;
        }
    }
}

int main() {
    int i, n;
    double x[N], y[N];

    printf("Enter the number of samples: ");
    scanf("%d", &n);

    printf("Enter the samples:\n");
    for (i = 0; i < n; i++) {
        scanf("%lf", &x[i]);
    }

    fft(x, n, 1);

    printf("Frequency domain representation:\n");
    for (i = 0; i < n; i++) {
        printf("%lf + %lfi\n", creal(x[i]), cimag(x[i]));
    }

    return 0;
}