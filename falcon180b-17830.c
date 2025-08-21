//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846

void FFT(double x[], int n, int isign) {
    int i, j, k, m, mmax, istep;
    double wtemp, wr, wpr, wpi, wi;

    mmax = 1;
    istep = 1;

    while (n > mmax) {
        mmax *= 2;
        istep *= 2;
    }

    m = mmax;
    while (m > n) {
        m = m / 2;
        istep = istep / 2;
    }

    for (i = 0; i < n; i++) {
        x[i] *= isign;
    }

    for (m = 1; m < n; m = m * 2) {
        istep = istep / 2;
        for (i = 0; i < n; i += m) {
            wtemp = 1.0;
            for (j = 0; j < m / 2; j++) {
                k = i + j + m / 2;
                wtemp *= -1.0 * wpr;
                wpr += wpi;
                wpi -= wtemp;
            }
            for (j = 0; j < m / 2; j++) {
                k = i + j;
                x[k] += x[k + m / 2];
                x[k] -= x[k + m / 2];
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] /= n;
    }
}

int main() {
    int i;
    double x[N];

    for (i = 0; i < N; i++) {
        x[i] = i;
    }

    FFT(x, N, 1);

    for (i = 0; i < N; i++) {
        printf("%lf\n", x[i]);
    }

    return 0;
}