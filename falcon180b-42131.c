//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define N 1024
#define FS 44100
#define PI 3.14159265358979323846

int main() {
    double x[N], y[N], z[N];
    double w[N], theta[N];
    int i, j;
    double t = 0.0;
    double dt = 1.0 / FS;

    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * i / N);
    }

    for (i = 0; i < N; i++) {
        y[i] = sin(2 * PI * i / N);
    }

    for (i = 0; i < N; i++) {
        theta[i] = 2 * PI * i / N;
    }

    for (i = 0; i < N; i++) {
        w[i] = 0.0;
    }

    while (t < 10.0) {
        for (i = 0; i < N; i++) {
            z[i] = 0.0;
            for (j = 0; j < N; j++) {
                z[i] += x[j] * y[i - j];
            }
        }

        for (i = 0; i < N; i++) {
            w[i] += z[i];
        }

        t += dt;
    }

    for (i = 0; i < N; i++) {
        printf("w[%d] = %lf\n", i, w[i]);
    }

    return 0;
}