//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define M 100
#define PI 3.14159265

void fft(double x[], int n, int inverse) {
    int i, j, k, l;
    double theta, w, wr, wi, *v;

    v = (double *) malloc(n * sizeof(double));

    for (i = 0; i < n; i++) {
        v[i] = x[i];
    }

    for (i = 1; i < n; i *= 2) {
        theta = PI / i;
        w = cos(theta);
        wr = -2 * w * w;
        wi = sin(theta);

        for (j = 0; j < n; j += 2 * i) {
            for (k = 0; k < i; k++) {
                l = j + k;
                v[l] += v[l + i] * wr;
                v[l + i] += v[l] * wi;
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] = v[i];
    }

    free(v);
}

int main() {
    double x[N], y[N];
    int i;

    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * i / N);
    }

    fft(x, N, 0);

    for (i = 0; i < N / 2; i++) {
        y[i] = x[i];
        y[i + N / 2] = x[i];
    }

    fft(y, N, 1);

    for (i = 0; i < N; i++) {
        x[i] = y[i];
    }

    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }

    return 0;
}