//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // Signal length
#define M 512 // Filter length
#define PI 3.14159265358979323846 // Pi

void create_filter(double h[], int m) {
    int i;
    for (i = 0; i < m; i++) {
        h[i] = 0.0;
    }
    h[0] = 1.0;
    h[m/2] = 1.0;
    for (i = 1; i < m/2; i++) {
        h[i] = sin(PI*i/(m-1));
    }
    for (i = m/2+1; i < m-1; i++) {
        h[i] = sin(PI*(i-(m-1)/2)/(m-1));
    }
}

void convolution(double x[], double h[], int n, int m, double y[]) {
    int i, j, k;
    for (i = 0; i < n; i++) {
        y[i] = 0.0;
        for (j = 0; j < m; j++) {
            k = i - j + m/2;
            if (k >= 0 && k < n) {
                y[i] += x[k] * h[j];
            }
        }
    }
}

int main() {
    double x[N], h[M], y[N];
    int i, n;

    // Generate input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2*PI*i/N);
    }

    // Apply low-pass filter
    create_filter(h, M);
    convolution(x, h, N, M, y);

    // Print results
    printf("Input signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Filtered signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");

    return 0;
}