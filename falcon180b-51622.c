//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 256
#define PI 3.14159265358979323846

void FFT(double x[], int n) {
    int i, j, k, l;
    double theta, w, wr, wi, t;
    double *v;

    v = (double *) malloc(n * sizeof(double));
    for (i = 0; i < n; i++) {
        v[i] = 0;
    }

    for (i = 0; i < n; i++) {
        v[i] = x[i];
    }

    for (l = 2; l <= n; l *= 2) {
        theta = PI / l;
        w = cos(theta);
        wr = -1.0 * sin(theta);
        for (i = 0; i < n; i += 2 * l) {
            for (j = 0; j < l / 2; j++) {
                t = w * v[i + j] - wr * v[i + j + l / 2];
                v[i + j] += v[i + j + l / 2];
                v[i + j + l / 2] = t;
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] = v[i];
    }

    free(v);
}

int main() {
    double x[N];
    int i;
    FILE *fp;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(0);
    }

    for (i = 0; i < N; i++) {
        fscanf(fp, "%lf", &x[i]);
    }

    FFT(x, N);

    fp = fopen("output.txt", "w");
    if (fp == NULL) {
        printf("Error opening output file.\n");
        exit(0);
    }

    for (i = 0; i < N; i++) {
        fprintf(fp, "%lf\n", x[i]);
    }

    fclose(fp);

    return 0;
}