//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // number of particles
#define dt 0.01 // time step
#define m 1.0 // particle mass
#define k 1.0 // spring constant
#define L 10.0 // spring length
#define g 9.8 // gravity

// initialize position and velocity of particles
void init(double x[], double v[]) {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = i * L / (N - 1);
        v[i] = 0.0;
    }
}

// calculate force on particle i due to spring and gravity
void force(double x[], double v[], double f[]) {
    int i;
    for (i = 0; i < N; i++) {
        f[i] = 0.0;
        if (i > 0) {
            f[i] -= k * (x[i] - x[i-1]) / L;
        }
        if (i < N - 1) {
            f[i] += k * (x[i+1] - x[i]) / L;
        }
        f[i] -= m * g;
    }
}

// update position and velocity of particles
void update(double x[], double v[], double a[], double x_new[], double v_new[]) {
    int i;
    for (i = 0; i < N; i++) {
        x_new[i] = x[i] + v[i] * dt + 0.5 * a[i] * dt * dt;
        v_new[i] = v[i] + a[i] * dt;
    }
}

int main() {
    double x[N], v[N], a[N], x_new[N], v_new[N];
    init(x, v);
    force(x, v, a);
    update(x, v, a, x_new, v_new);
    printf("Initial positions:\n");
    for (int i = 0; i < N; i++) {
        printf("%f\n", x[i]);
    }
    printf("Final positions:\n");
    for (int i = 0; i < N; i++) {
        printf("%f\n", x_new[i]);
    }
    return 0;
}