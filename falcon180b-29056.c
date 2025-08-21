//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: curious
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
        x[i] = (double)i * L / (N - 1);
        v[i] = 0.0;
    }
}

void verlet() {
    int i;
    for (i = 0; i < N - 1; i++) {
        f[i] = -f[i + 1];
    }
    f[N - 1] = 0.0;

    for (i = 0; i < N; i++) {
        x[i] += v[i] * dt + 0.5 * f[i] * dt * dt;
        v[i] += f[i] * dt;
    }
}

void output() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%lf %lf\n", x[i], v[i]);
    }
}

int main() {
    srand(time(NULL));

    init();

    int i;
    for (i = 0; i < 1000; i++) {
        verlet();
        output();
    }

    return 0;
}