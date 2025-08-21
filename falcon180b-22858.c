//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define M 512
#define TWOPI 6.283185307179586476925286766559005768394338798750211641495392317179586476925286766559

void fir_filter(double *x, double *y, double *h) {
    int i, j, k;
    double sum = 0.0;
    for (i = 0; i < N; i++) {
        sum = 0.0;
        for (j = 0; j < M; j++) {
            sum += h[j] * x[(i - j) % N];
        }
        y[i] = sum;
    }
}

int main() {
    int i;
    double x[N], y[N], h[M];
    FILE *fp;

    // generate input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(i * TWOPI / N);
    }

    // generate FIR filter coefficients
    fp = fopen("h.txt", "r");
    if (fp == NULL) {
        printf("Error opening h.txt\n");
        exit(1);
    }
    for (i = 0; i < M; i++) {
        fscanf(fp, "%lf", &h[i]);
    }
    fclose(fp);

    // apply FIR filter
    fir_filter(x, y, h);

    // save output signal
    fp = fopen("y.txt", "w");
    if (fp == NULL) {
        printf("Error opening y.txt\n");
        exit(1);
    }
    for (i = 0; i < N; i++) {
        fprintf(fp, "%lf\n", y[i]);
    }
    fclose(fp);

    return 0;
}