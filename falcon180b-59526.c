//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define dt 0.01
#define L 10.0
#define M 1.0
#define K 1.0
#define G 9.81
#define PI 3.14159265358979323846

double x[N], v[N], f[N];
double y[N], a[N];

void init() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = 0.0;
        v[i] = 0.0;
        f[i] = 0.0;
        y[i] = 0.0;
        a[i] = 0.0;
    }
}

void boundary() {
    int i;
    for (i = 0; i < N; i++) {
        if (x[i] < 0.0) {
            x[i] = L;
            v[i] = -v[i];
        } else if (x[i] > L) {
            x[i] = 0.0;
            v[i] = -v[i];
        }
    }
}

void verlet() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] += v[i] * dt;
        v[i] += (f[i] + a[i]) * dt;
        a[i] += (f[i] - K * x[i]) * dt;
    }
}

void force() {
    int i;
    for (i = 0; i < N; i++) {
        f[i] = -K * x[i];
    }
}

void acceleration() {
    int i;
    for (i = 0; i < N; i++) {
        y[i] = x[i] + 0.5 * v[i] * dt;
        a[i] += G * M * (y[i] - L) / (L * L);
    }
}

void output() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%f %f %f %f %f\n", x[i], v[i], f[i], y[i], a[i]);
    }
}

int main() {
    int i;
    init();
    for (i = 0; i < 10000; i++) {
        verlet();
        force();
        acceleration();
        boundary();
    }
    output();
    return 0;
}