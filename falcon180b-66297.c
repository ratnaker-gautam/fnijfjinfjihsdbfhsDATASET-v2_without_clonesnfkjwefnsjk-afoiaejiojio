//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define M 1024
#define PI 3.14159265358979323846

int main() {

    float x[N];
    float y[N];
    float h[M];
    float f[N];

    float t = 0.0;
    float dt = 0.001;
    float alpha = 0.05;
    float beta = 0.0;
    int i, j, k, n;

    for (i = 0; i < N; i++) {
        x[i] = 0.0;
        y[i] = 0.0;
    }

    for (i = 0; i < M; i++) {
        h[i] = 0.0;
    }

    for (i = 0; i < N; i++) {
        f[i] = sin(2 * PI * (t * i / dt));
    }

    for (i = 0; i < M; i++) {
        h[i] = (1.0 - alpha) * h[i] + alpha * f[0];
    }

    for (i = 0; i < N; i++) {
        y[i] = 0.0;
        for (j = 0; j < M; j++) {
            y[i] += h[j] * sin(2 * PI * (t * (i - j) / dt));
        }
    }

    for (i = 0; i < M; i++) {
        h[i] = (1.0 - alpha) * h[i] + alpha * y[0];
    }

    for (i = 0; i < N; i++) {
        x[i] = y[i];
    }

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            h[j] = (1.0 - alpha) * h[j] + alpha * x[i];
        }
        y[i] = 0.0;
        for (j = 0; j < M; j++) {
            y[i] += h[j] * sin(2 * PI * (t * (i - j) / dt));
        }
        x[i] = y[i];
    }

    for (i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }

    return 0;
}