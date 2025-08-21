//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define dt 0.01
#define L 1.0
#define m 0.1
#define k 0.1
#define g 9.8

double x[N], v[N], f[N];

void init() {
    for (int i = 0; i < N; ++i) {
        x[i] = (double)i / (N - 1) * L;
        v[i] = 0.0;
    }
}

void apply_force() {
    for (int i = 0; i < N; ++i) {
        f[i] = 0.0;
    }
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            double r = sqrt(pow(x[i] - x[j], 2.0) + pow(v[i] - v[j], 2.0));
            double F = k * m * g * pow(r, -3.0);
            double dx = x[i] - x[j];
            double dy = v[i] - v[j];
            double angle = atan2(dy, dx);
            double Fx = F * cos(angle);
            double Fy = F * sin(angle);
            f[i] += Fx;
            f[j] -= Fx;
            f[i] += Fy;
            f[j] -= Fy;
        }
    }
}

void update() {
    for (int i = 0; i < N; ++i) {
        v[i] += f[i] * dt;
        x[i] += v[i] * dt;
    }
}

void output() {
    for (int i = 0; i < N; ++i) {
        printf("%lf %lf\n", x[i], v[i]);
    }
}

int main() {
    init();
    apply_force();
    for (int i = 0; i < 100; ++i) {
        update();
        output();
    }
    return 0;
}