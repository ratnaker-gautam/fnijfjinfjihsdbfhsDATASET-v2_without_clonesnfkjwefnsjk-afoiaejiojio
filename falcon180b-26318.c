//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 500
#define dt 0.01

double x[N], v[N], f[N];

void init() {
    int i;
    for (i = 0; i < N; ++i) {
        x[i] = (double)i / (N - 1) * 2 - 1;
        v[i] = 0;
        f[i] = 0;
    }
}

void compute_forces() {
    int i, j;
    for (i = 0; i < N; ++i) {
        f[i] = 0;
        for (j = 0; j < N; ++j) {
            if (i!= j) {
                double r = x[i] - x[j];
                if (r > 0) {
                    f[i] += r * 0.1;
                } else {
                    f[j] -= r * 0.1;
                }
            }
        }
    }
}

void update_velocities() {
    int i;
    for (i = 0; i < N; ++i) {
        v[i] += f[i] * dt;
        x[i] += v[i] * dt;
        if (x[i] > 1) {
            x[i] = 2 - x[i];
            v[i] = -v[i];
        } else if (x[i] < -1) {
            x[i] = -2 - x[i];
            v[i] = -v[i];
        }
    }
}

void print_state() {
    int i;
    for (i = 0; i < N; ++i) {
        printf("%f ", x[i]);
    }
    printf("\n");
}

int main() {
    init();
    while (1) {
        compute_forces();
        update_velocities();
        print_state();
        usleep(100000);
    }
    return 0;
}