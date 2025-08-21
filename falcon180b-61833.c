//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define dt 0.01
#define L 10.0
#define m 1.0
#define k 1.0
#define g 9.8

double x[N], v[N], f[N];

void init() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = (double)i / (N - 1) * L;
        v[i] = 0.0;
    }
}

void apply_forces() {
    int i;
    for (i = 0; i < N; i++) {
        f[i] = k * (x[i] - x[0]) - m * g;
    }
}

void update_velocity() {
    int i;
    for (i = 0; i < N; i++) {
        v[i] += f[i] * dt;
    }
}

void update_position() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] += v[i] * dt;
    }
}

void print_state() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%f %f\n", x[i], v[i]);
    }
}

int main() {
    int i;
    init();
    for (i = 0; i < 100; i++) {
        apply_forces();
        update_velocity();
        update_position();
        print_state();
    }
    return 0;
}