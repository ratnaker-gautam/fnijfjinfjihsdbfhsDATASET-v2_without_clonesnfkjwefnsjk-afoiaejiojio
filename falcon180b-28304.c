//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 9.8
#define dt 0.001
#define dx 0.01
#define damping 0.5

double x[1000], v[1000], f[1000], a[1000];
int n = 1;

void init() {
    for (int i = 0; i < n; i++) {
        x[i] = i * dx;
        v[i] = 0;
        f[i] = 0;
        a[i] = 0;
    }
}

void apply_forces() {
    for (int i = 0; i < n - 1; i++) {
        double k = G * (x[i] - x[i + 1]) / pow(dx, 2);
        double b = -damping * v[i];
        f[i] = k + b;
    }
    f[n - 1] = 0;
}

void update_velocities() {
    for (int i = 0; i < n - 1; i++) {
        v[i] += dt * (f[i] - f[i + 1]) / dx;
    }
}

void update_positions() {
    for (int i = 0; i < n - 1; i++) {
        x[i] += dt * v[i];
    }
}

int main() {
    init();
    while (1) {
        apply_forces();
        update_velocities();
        update_positions();
        for (int i = 0; i < n; i++) {
            printf("%lf %lf\n", x[i], v[i]);
        }
        usleep(100000);
    }
    return 0;
}