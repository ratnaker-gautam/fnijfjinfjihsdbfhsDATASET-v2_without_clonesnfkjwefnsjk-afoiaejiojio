//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024

void fft(double* x, int n) {
    int i, j, k, m;
    double w, t;
    double* even = malloc(n * sizeof(double));
    double* odd = malloc(n * sizeof(double));

    for (i = 0; i < n; i++) {
        even[i] = x[i];
        odd[i] = 0;
    }

    for (m = 1; m <= log2(n); m++) {
        for (i = 0; i < n; i += 2*m) {
            for (j = 0; j < m; j++) {
                k = i + j;
                w = cos(2*M_PI/n*j*i);
                t = even[k] + odd[k];
                even[k] = even[k] - odd[k];
                odd[k] = t*w;
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] = even[i];
    }

    free(even);
    free(odd);
}

int main() {
    double x[N];
    int i;

    for (i = 0; i < N; i++) {
        x[i] = sin(2*M_PI*i/N);
    }

    fft(x, N);

    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }

    return 0;
}