//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define M 256
#define MAX_ITER 100
#define EPS 1e-6

typedef struct {
    float re;
    float im;
} Complex;

void init_array(float *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 2? 1.0 : 0.0;
    }
}

void fft(float *arr, int n, int m, int dir) {
    int i, j, k, l, is, js, ks;
    float theta = M_PI / n;
    Complex *c = (Complex *)malloc(n * sizeof(Complex));

    for (i = 0; i < n; i++) {
        c[i].re = arr[i];
        c[i].im = 0.0;
    }

    for (l = 2; l <= n; l *= 2) {
        for (i = 0; i < n; i += l) {
            for (j = 0; j < l / 2; j++) {
                is = i + j;
                js = i + l / 2 - 1 - j;
                c[is].re -= c[js].re;
                c[is].im -= c[js].im;
            }
        }
    }

    for (i = 0; i < n; i++) {
        arr[i] = c[i].re;
    }

    free(c);
}

int main() {
    float *arr1 = (float *)malloc(N * sizeof(float));
    float *arr2 = (float *)malloc(N * sizeof(float));
    int iter;

    init_array(arr1, N);
    init_array(arr2, N);

    for (iter = 0; iter < MAX_ITER; iter++) {
        fft(arr1, N, M, 1);
        fft(arr2, N, M, 1);

        for (int i = 0; i < N; i++) {
            arr1[i] *= arr2[i];
        }

        fft(arr1, N, M, -1);

        for (int i = 0; i < N; i++) {
            arr1[i] /= N;
        }
    }

    printf("Converged after %d iterations.\n", iter);

    free(arr1);
    free(arr2);

    return 0;
}