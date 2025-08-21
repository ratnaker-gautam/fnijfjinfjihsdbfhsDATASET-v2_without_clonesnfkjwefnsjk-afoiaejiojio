//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define L 10.0
#define dt 0.01

double x[N], v[N], f[N];

void init() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = (double) rand() / RAND_MAX * L;
        v[i] = (double) rand() / RAND_MAX * 2 * L / dt;
    }
}

void verlet() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] += v[i] * dt + 0.5 * f[i] * dt * dt;
        v[i] += f[i] * dt;
    }
}

void force(double *f) {
    int i;
    for (i = 0; i < N; i++) {
        f[i] = 0.0;
        int j = rand() % N;
        double r = x[i] - x[j];
        if (r < L) {
            double fmag = 24.0 * pow(L - r, 7.0);
            double unit_r = r / L;
            double unit_v = v[i] - v[j];
            f[i] += fmag * unit_r * unit_v;
            f[j] -= fmag * unit_r * unit_v;
        }
    }
}

void print() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%f %f\n", x[i], v[i]);
    }
}

int main() {
    srand(time(NULL));
    init();
    int i;
    for (i = 0; i < 100000; i++) {
        force(f);
        verlet();
        print();
    }
    return 0;
}