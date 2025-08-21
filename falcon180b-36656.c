//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100
#define PI 3.14159265358979323846

void fft(double x[], int n) {
    int i, j, k, l;
    double w, wr, wi, tr, ti;

    for (i = 0; i < n; i++) {
        x[i] /= n;
    }

    for (l = 1; l < n; l *= 2) {
        for (i = 0; i < n; i += 2 * l) {
            w = PI / l;
            tr = 1.0;
            ti = 0.0;

            for (j = 0; j < l / 2; j++) {
                k = i + j + l / 2;
                wr = tr * cos(w * (2 * j + 1) / l) - ti * sin(w * (2 * j + 1) / l);
                ti = tr * sin(w * (2 * j + 1) / l) + ti * cos(w * (2 * j + 1) / l);
                tr = wr;
            }

            for (j = 0; j < l; j++) {
                k = i + j;
                x[k] += tr * x[k + l / 2] - ti * x[k + l / 2 + l / 2];
            }
        }
    }
}

int main() {
    int i;
    double x[N], y[N];

    for (i = 0; i < N; i++) {
        x[i] = 0.0;
        y[i] = 0.0;
    }

    x[0] = 1.0;
    x[N / 2] = 1.0;

    fft(x, N);

    for (i = 0; i < N; i++) {
        printf("%lf ", x[i]);
    }

    return 0;
}