//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100

int main() {
    int i, j, k;
    double mass[N];
    double x[N], y[N], z[N];
    double acc[N][3];
    double force[N][3];

    for (i = 0; i < N; i++) {
        mass[i] = rand() % 1000;
        x[i] = rand() % 1000;
        y[i] = rand() % 1000;
        z[i] = rand() % 1000;
    }

    for (i = 0; i < N; i++) {
        acc[i][0] = 0.0;
        acc[i][1] = 0.0;
        acc[i][2] = 0.0;
        force[i][0] = 0.0;
        force[i][1] = 0.0;
        force[i][2] = 0.0;
    }

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (i != j) {
                double dx = x[i] - x[j];
                double dy = y[i] - y[j];
                double dz = z[i] - z[j];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force_magnitude = mass[i] * mass[j] / distance * distance;
                force[i][0] += force_magnitude * dx / distance;
                force[i][1] += force_magnitude * dy / distance;
                force[i][2] += force_magnitude * dz / distance;
                acc[j][0] -= force_magnitude * dx / mass[j];
                acc[j][1] -= force_magnitude * dy / mass[j];
                acc[j][2] -= force_magnitude * dz / mass[j];
            }
        }
    }

    for (i = 0; i < N; i++) {
        x[i] += acc[i][0] * 0.1;
        y[i] += acc[i][1] * 0.1;
        z[i] += acc[i][2] * 0.1;
    }

    for (i = 0; i < N; i++) {
        printf("Mass: %.2lf, Position: (%.2lf, %.2lf, %.2lf), Acceleration: (%.2lf, %.2lf, %.2lf)\n", mass[i], x[i], y[i], z[i], acc[i][0], acc[i][1], acc[i][2]);
    }

    return 0;
}