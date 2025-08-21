//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define T 100
#define L 10.0
#define dt 0.01

void init(double x[], double v[]) {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = i * L / (N - 1);
        v[i] = 0.0;
    }
}

void force(double x[], double v[], double f[]) {
    int i;
    for (i = 0; i < N; i++) {
        f[i] = 0.0;
    }
}

void boundary(double x[], double v[], double f[]) {
    int i;
    for (i = 0; i < N; i++) {
        if (x[i] < 0.0) {
            x[i] = 0.0;
            v[i] = -v[i];
        }
        if (x[i] > L) {
            x[i] = L;
            v[i] = -v[i];
        }
    }
}

void update(double x[], double v[], double a[], double f[]) {
    int i;
    for (i = 0; i < N; i++) {
        v[i] += a[i] * dt;
        x[i] += v[i] * dt;
    }
}

void output(double x[], double v[], double a[], double f[]) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%lf %lf %lf %lf\n", x[i], v[i], a[i], f[i]);
    }
}

int main() {
    double x[N], v[N], a[N], f[N];
    double *px, *pv, *pa, *pf;
    double **dev;
    int i, j;

    init(x, v);

    for (i = 0; i < N; i++) {
        printf("%lf %lf\n", x[i], v[i]);
    }

    for (i = 0; i < T; i++) {
        force(x, v, f);
        boundary(x, v, f);
        update(x, v, a, f);
        output(x, v, a, f);
    }

    return 0;
}