//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 10000
#define L 10.0
#define dt 0.001
#define m 1.0
#define k 1.0
#define T 1.0

double x[N], v[N], f[N];
double temp[N];
double pi = 3.14159265358979323846;

void init() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = i * L / (N - 1);
        v[i] = 0.0;
    }
}

void boundary() {
    int i;
    for (i = 0; i < N; i++) {
        if (x[i] < 0.0) {
            x[i] = L + x[i];
        } else if (x[i] > L) {
            x[i] = 0.0 + x[i];
        }
    }
}

void verlet() {
    int i;
    for (i = 0; i < N; i++) {
        temp[i] = 2.0 * x[i] - x[i - 1];
        x[i] += v[i] * dt + 0.5 * dt * dt * temp[i];
    }
}

void force(double t) {
    int i;
    for (i = 0; i < N; i++) {
        f[i] = -k * sin(pi * x[i] / L);
    }
}

void update_velocity() {
    int i;
    for (i = 1; i < N - 1; i++) {
        v[i] += (f[i + 1] - f[i - 1]) / (2.0 * dt);
    }
}

void output(double t) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%lf %lf %lf\n", x[i], v[i], temp[i]);
    }
}

int main() {
    srand(time(NULL));
    init();
    boundary();
    double t = 0.0;
    while (t < T) {
        verlet();
        force(t);
        update_velocity();
        output(t);
        t += dt;
    }
    return 0;
}