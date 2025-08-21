//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>

#define N 1000
#define dt 0.01

double x[N], v[N];
double force[N];
double mass = 1.0;
double k = 1.0;
double d = 0.5;

void init() {
    for (int i = 0; i < N; i++) {
        x[i] = i * d;
        v[i] = 0.0;
    }
}

void apply_force() {
    for (int i = 0; i < N; i++) {
        force[i] = k * (x[i] - x[i-1]) / d;
    }
}

void update_velocity() {
    for (int i = 0; i < N; i++) {
        v[i] += force[i] * dt;
    }
}

void update_position() {
    for (int i = 0; i < N; i++) {
        x[i] += v[i] * dt;
    }
}

void print_state() {
    for (int i = 0; i < N; i++) {
        printf("%f %f\n", x[i], v[i]);
    }
}

int main() {
    init();
    apply_force();
    for (int t = 0; t < 100; t++) {
        update_velocity();
        update_position();
        print_state();
    }
    return 0;
}