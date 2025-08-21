//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define dt 0.001
#define g 9.81

double x[N], v[N], a[N];
double k[N], m[N];

void init() {
    for(int i=0;i<N;i++) {
        x[i] = 0.0;
        v[i] = 0.0;
        a[i] = 0.0;
        k[i] = 0.0;
        m[i] = 1.0;
    }
}

void apply_forces() {
    for(int i=0;i<N;i++) {
        a[i] = -g;
    }
}

void update_positions() {
    for(int i=0;i<N;i++) {
        v[i] += a[i]*dt;
        x[i] += v[i]*dt;
    }
}

void print_results() {
    for(int i=0;i<N;i++) {
        printf("Particle %d: Position = %.4f m, Velocity = %.4f m/s, Acceleration = %.4f m/s^2\n", i+1, x[i], v[i], a[i]);
    }
}

int main() {
    init();
    int t = 0;
    while(t < 100) {
        apply_forces();
        update_positions();
        print_results();
        t++;
    }
    return 0;
}