//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define dt 0.01
#define g 9.81
#define v_0 10
#define h_0 0
#define l_0 0
#define m 1

double x[N], v[N], a[N], t[N];

void init() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = i * l_0 / (N - 1);
        v[i] = v_0;
        a[i] = 0;
        t[i] = 0;
    }
}

void bnd_cond(int i) {
    if (x[i] >= 0 && x[i] <= l_0) {
        v[i] = -v[i];
        a[i] = -a[i];
        t[i] += dt;
    } else {
        printf("Error: Particle %d out of bounds\n", i);
        exit(1);
    }
}

void euler() {
    int i;
    for (i = 0; i < N; i++) {
        v[i] += a[i] * dt;
        x[i] += v[i] * dt;
        a[i] += -g * dt;
    }
}

void output() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%f %f %f %f\n", x[i], v[i], a[i], t[i]);
    }
}

int main() {
    int i;
    init();
    for (t[0] = 0; t[0] < 10; t[0] += dt) {
        euler();
        for (i = 1; i < N; i++) {
            bnd_cond(i);
        }
    }
    output();
    return 0;
}