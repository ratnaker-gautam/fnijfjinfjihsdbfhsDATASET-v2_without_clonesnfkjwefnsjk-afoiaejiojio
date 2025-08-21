//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define PI 3.14159265358979323846
#define FS 44100
#define F_CUTOFF 1000

int main() {
    FILE *fp;
    int i, n;
    float x[N], y[N], h[N];
    complex float X[N], Y[N];

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    for (i = 0; i < N; i++) {
        fscanf(fp, "%f", &x[i]);
    }

    fclose(fp);

    for (i = 0; i < N; i++) {
        h[i] = 0;
        for (n = 0; n < N; n++) {
            h[i] += x[n] * cos(2 * PI * (i - n) / N);
        }
    }

    for (i = 0; i < N; i++) {
        Y[i] = 0;
        for (n = 0; n < N; n++) {
            Y[i] += h[n] * cos(2 * PI * (i - n) / N);
        }
    }

    for (i = 0; i < N; i++) {
        X[i] = x[i] + 1j * Y[i];
    }

    for (i = 0; i < N; i++) {
        X[i] = X[i] * exp(-1j * 2 * PI * F_CUTOFF / FS * i);
    }

    for (i = 0; i < N; i++) {
        y[i] = creal(X[i]);
    }

    fp = fopen("output.txt", "w");
    if (fp == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }

    for (i = 0; i < N; i++) {
        fprintf(fp, "%f\n", y[i]);
    }

    fclose(fp);

    return 0;
}