//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000

void FFT(double x[], int n, int isign) {
    int i, j, k, l;
    double w, wr, wi, wpr, wpi, theta;

    theta = (2 * M_PI) / n;
    wpr = cos(theta / 2);
    wpi = sin(theta / 2);

    for (l = 2; l <= n; l *= 2) {
        for (i = 0; i < n; i += l) {
            for (j = 0; j < l / 2; j++) {
                k = i + j;
                w = wpr * x[k] + wpi * x[k + l / 2];
                x[k] = x[k + l / 2] - w;
                x[k + l / 2] += w;
            }
        }
        wpr = wpr * wpr - wpi * wpi;
        wpi = 2 * wpr * wpi;
    }

    if (isign == -1) {
        for (i = 0; i < n; i++) {
            x[i] /= n;
        }
    }
}

int main() {
    double x[N], y[N];
    int i;

    for (i = 0; i < N; i++) {
        x[i] = sin(2 * M_PI * i / N);
        y[i] = 0;
    }

    FFT(x, N, 1);
    FFT(y, N, -1);

    for (i = 0; i < N / 2; i++) {
        printf("%f %f\n", x[i], y[i]);
    }

    return 0;
}