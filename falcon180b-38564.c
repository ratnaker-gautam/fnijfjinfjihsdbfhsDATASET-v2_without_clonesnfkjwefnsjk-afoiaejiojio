//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define PI 3.14159265358979323846

void compute_fft(double *x, double *y, int n) {
    int i, j, k, l;
    double theta, w, wk, t;
    
    for (i = 0; i < n; i++) {
        y[i] = x[i];
    }
    
    for (l = 2; l <= n; l *= 2) {
        theta = PI / l;
        w = cos(theta);
        wk = sin(theta);
        for (i = 0; i < n; i += 2 * l) {
            for (j = 0; j < l; j++) {
                t = wk * y[i + j];
                y[i + j] = y[i + j] + t;
                y[i + j + l] = y[i + j + l] - t;
            }
        }
    }
    
    for (i = 0; i < n; i++) {
        y[i] /= n;
    }
}

int main() {
    double x[N], y[N];
    int i;
    
    for (i = 0; i < N; i++) {
        x[i] = i;
    }
    
    compute_fft(x, y, N);
    
    printf("Original signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");
    
    printf("FFT of signal:\n");
    for (i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");
    
    return 0;
}