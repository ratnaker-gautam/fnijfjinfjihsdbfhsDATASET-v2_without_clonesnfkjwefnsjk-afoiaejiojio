//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define dt 0.01
#define g 9.81
#define k 0.1
#define m 1.0

double x[N], v[N], f[N];

void init() {
    for (int i = 0; i < N; i++) {
        x[i] = 0;
        v[i] = 0;
        f[i] = 0;
    }
}

void compute_forces() {
    for (int i = 1; i < N - 1; i++) {
        f[i] = k * (x[i + 1] - x[i]) + f[i - 1] - f[i + 1];
    }
}

void update_velocities() {
    for (int i = 1; i < N - 1; i++) {
        v[i] += (f[i + 1] - f[i - 1]) * dt / m;
    }
}

void update_positions() {
    for (int i = 1; i < N - 1; i++) {
        x[i] += v[i] * dt;
    }
}

void print_state() {
    printf("Time: %f\n", 0);
    for (int i = 0; i < N; i++) {
        printf("%f %f %f\n", x[i], v[i], f[i]);
    }
}

int main() {
    init();
    for (int t = 0; t < 100; t++) {
        compute_forces();
        update_velocities();
        update_positions();
        print_state();
    }
    return 0;
}