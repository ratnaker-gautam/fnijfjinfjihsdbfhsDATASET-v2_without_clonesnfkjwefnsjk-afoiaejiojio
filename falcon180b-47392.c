//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000
#define dt 0.01
#define dx 1.0
#define dy 1.0
#define damping 0.1
#define k 1.0

double u[N];
double v[N];
double x[N];
double y[N];

void init(int n) {
    for (int i = 0; i < n; i++) {
        x[i] = i * dx;
        y[i] = 0.0;
        u[i] = 0.0;
        v[i] = 0.0;
    }
}

void apply_damping(int n) {
    for (int i = 0; i < n; i++) {
        u[i] *= damping;
        v[i] *= damping;
    }
}

void apply_force(int n) {
    for (int i = 0; i < n; i++) {
        u[i] += k * (y[i] - y[i-1]);
        v[i] += k * (y[i+1] - y[i]);
    }
}

void update(int n) {
    for (int i = 0; i < n; i++) {
        u[i] += dt * (u[i] + u[i+1] + u[i-1] + v[i] + v[i+1] + v[i-1]);
        v[i] += dt * (v[i] + v[i+1] + v[i-1] + u[i] + u[i+1] + u[i-1]);
        x[i] += dt * u[i];
        y[i] += dt * v[i];
    }
}

void print(int n) {
    for (int i = 0; i < n; i++) {
        printf("%f %f\n", x[i], y[i]);
    }
}

int main() {
    srand(time(NULL));
    init(N);
    for (int t = 0; t < 1000; t++) {
        apply_damping(N);
        apply_force(N);
        update(N);
        print(N);
    }
    return 0;
}