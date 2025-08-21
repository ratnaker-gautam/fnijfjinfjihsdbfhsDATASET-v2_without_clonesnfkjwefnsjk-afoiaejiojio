//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000
#define L 10.0
#define dt 0.01
#define m 1.0
#define k (m*pow(L, -2.0))
#define e 1.0
#define T 0.1

double x[N], v[N], f[N];

void init() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = (double) i / (N - 1) * L;
        v[i] = 0.0;
    }
}

void force() {
    int i;
    for (i = 0; i < N; i++) {
        f[i] = 0.0;
    }
    f[0] = e;
    f[N - 1] = -e;
}

void velocity_verlet() {
    int i;
    for (i = 1; i < N - 1; i++) {
        v[i] += 0.5 * f[i] * dt;
        x[i] += v[i] * dt;
    }
}

void boundary_conditions() {
    int i;
    for (i = 0; i < N; i++) {
        if (x[i] < 0.0) {
            x[i] = 0.0;
            v[i] = 0.0;
        }
        if (x[i] > L) {
            x[i] = L;
            v[i] = 0.0;
        }
    }
}

void print_results() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%f %f\n", x[i], v[i]);
    }
}

int main() {
    srand(time(NULL));
    init();
    force();
    while (1) {
        velocity_verlet();
        boundary_conditions();
        print_results();
        usleep(T * 1000000.0);
    }
    return 0;
}