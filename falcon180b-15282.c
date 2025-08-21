//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI 3.14159265358979323846

void FFT(float x[], int n) {
    int i, j, k, m;
    float t, u, v, w;

    for (i = 1; i < n; i++) {
        for (j = 0; j < n; j += i << 1) {
            t = x[j + i] * cos(2 * PI * (j * i) / n);
            u = x[j] - t;
            x[j] = u;
            x[j + i] += t;
        }
    }
}

void FFT_reverse(float x[], int n) {
    int i, j, k, m;
    float t, u, v, w;

    for (i = 1; i < n; i <<= 1) {
        for (j = 0; j < n; j += i) {
            for (k = 0; k < i; k++) {
                t = x[j + k] * cos(2 * PI * (k * (n / i)) / n);
                u = x[j + k + i / 2] * cos(2 * PI * (k * (n / i)) / n);
                x[j + k] = u - t;
                x[j + k + i / 2] += t;
            }
        }
    }
}

int main() {
    float x[N];
    int i;

    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * i / N);
    }

    FFT(x, N);

    printf("The original signal is:\n");
    for (i = 0; i < N; i++) {
        printf("%f\t", x[i]);
    }

    FFT_reverse(x, N);

    printf("\nThe frequency domain representation is:\n");
    for (i = 0; i < N; i++) {
        printf("%f\t", x[i]);
    }

    return 0;
}