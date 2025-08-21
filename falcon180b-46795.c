//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define L 10.0
#define T 100.0
#define dt 0.01
#define kB 1.38e-23
#define m 1.0

double x[N], v[N], f[N];

void init() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = (double) i / N * L;
        v[i] = 0.0;
    }
}

void collision() {
    int i, j;
    double dx, dv;
    for (i = 0; i < N - 1; i++) {
        for (j = i + 1; j < N; j++) {
            dx = x[j] - x[i];
            if (dx < 0.0) {
                dx += L;
            }
            dv = v[j] - v[i];
            if (dv < 0.0) {
                dv += 2.0 * kB * T / m;
            } else {
                dv -= 2.0 * kB * T / m;
            }
            f[i] += -dv * dx / dt;
            f[j] += dv * dx / dt;
        }
    }
    for (i = 0; i < N; i++) {
        v[i] += f[i] * dt;
        x[i] += v[i] * dt;
        if (x[i] >= L) {
            x[i] -= L;
        } else if (x[i] <= 0.0) {
            x[i] += L;
        }
    }
}

void output() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%lf %lf\n", x[i], v[i]);
    }
}

int main() {
    int i;
    srand(time(NULL));
    init();
    for (i = 0; i < 10000; i++) {
        collision();
        output();
    }
    return 0;
}