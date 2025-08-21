//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 8
#define M 4

void fft(double x[], int n) {
    int i, j, k, m, is;
    double w, wr, wi, tr, ti;
    double even[N], odd[N];

    for (i = 0; i < n; i++) {
        even[i] = x[i];
        odd[i] = 0;
    }

    for (m = 1; m < n; m *= 2) {
        for (i = 0; i < n; i += 2 * m) {
            for (j = 0; j < m; j++) {
                tr = even[i + j];
                ti = odd[i + j];
                even[i + j] = even[i + j + m] - tr;
                even[i + j + m] += tr;
                odd[i + j] = odd[i + j + m] - ti;
                odd[i + j + m] += ti;
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] = even[i];
    }
}

int main() {
    double x[N] = { 1, 2, 3, 4, 5, 6, 7, 8 };

    printf("Input signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }

    fft(x, N);

    printf("\nOutput signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }

    return 0;
}