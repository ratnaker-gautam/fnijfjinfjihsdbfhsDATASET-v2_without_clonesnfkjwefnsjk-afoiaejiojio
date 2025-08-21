//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 256
#define M 256
#define PI 3.14159265358979323846

void fft(double x[], int n) {
    int i, j, k, l;
    double w, theta;
    complex double *X = (complex double*)malloc(n*sizeof(complex double));

    for (i = 0; i < n; i++) {
        X[i] = (double)x[i] + (double)x[i]*I;
    }

    for (k = 1; k < n; k *= 2) {
        theta = PI/k;
        w = cos(theta) - I*sin(theta);

        for (i = 0; i < n; i += 2*k) {
            for (j = 0; j < k; j++) {
                l = i + j;
                X[l] = X[l] + w*X[i+j];
                X[l+k] = X[l+k] - w*X[i+j];
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] = creal(X[i]);
    }

    free(X);
}

int main() {
    int i, j, k;
    double x[N], y[M];
    FILE *fp;

    // Generate random signal
    for (i = 0; i < N; i++) {
        x[i] = rand() % 100;
    }

    // Perform FFT on signal
    fft(x, N);

    // Write FFT results to file
    fp = fopen("fft_results.txt", "w");

    for (i = 0; i < N/2; i++) {
        fprintf(fp, "%d\t%lf\t%lf\n", i, x[i], x[i+N/2]);
    }

    fclose(fp);

    // Apply window function to signal
    for (i = 0; i < N; i++) {
        x[i] *= 0.5*(1 - cos(2*PI*i/N));
    }

    // Perform inverse FFT on windowed signal
    fft(x, N);

    // Write inverse FFT results to file
    fp = fopen("ifft_results.txt", "w");

    for (i = 0; i < N; i++) {
        fprintf(fp, "%d\t%lf\n", i, x[i]);
    }

    fclose(fp);

    return 0;
}