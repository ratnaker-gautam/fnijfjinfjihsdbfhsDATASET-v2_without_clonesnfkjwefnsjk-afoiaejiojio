//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double mass;
    char *name;
} Body;

Body bodies[] = {
    {0, 0, 0, 0, 0, 0, 1.989e30, "Sun"},
    {5.79e10, 0, 0, 0, 12.44e3, 0, 3.3e23, "Mercury"},
    {1.082e11, 0, 0, 0, 22.48e3, 0, 4.86e24, "Venus"},
    {1.496e11, 0, 0, 0, 29.78e3, 0, 5.97e24, "Earth"},
    {2.279e11, 0, 0, 0, 34.39e3, 0, 6.42e23, "Mars"},
    {7.785e11, 0, 0, 0, 13.06e3, 0, 1.898e27, "Jupiter"},
    {1.434e12, 0, 0, 0, 9.68e3, 0, 5.68e26, "Saturn"},
    {2.874e12, 0, 0, 0, 6.80e3, 0, 8.68e25, "Uranus"},
    {4.498e12, 0, 0, 0, 5.43e3, 0, 1.02e26, "Neptune"}
};

const int N_BODIES = sizeof(bodies) / sizeof(Body);

void calculate_forces(Body *bodies, int n_bodies) {
    for (int i = 0; i < n_bodies; i++) {
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
    }

    for (int i = 0; i < n_bodies; i++) {
        for (int j = i + 1; j < n_bodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;

            double r = sqrt(dx * dx + dy * dy + dz * dz);

            double force = (6.674e-11) * bodies[i].mass * bodies[j].mass / (r * r);

            bodies[i].vx += force * dx / r;
            bodies[i].vy += force * dy / r;
            bodies[i].vz += force * dz / r;

            bodies[j].vx -= force * dx / r;
            bodies[j].vy -= force * dy / r;
            bodies[j].vz -= force * dz / r;
        }
    }
}

void update_positions(Body *bodies, int n_bodies, double dt) {
    for (int i = 0; i < n_bodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

int main() {
    double t = 0;
    double dt = 1000;

    while (t < 1e8) {
        calculate_forces(bodies, N_BODIES);
        update_positions(bodies, N_BODIES, dt);

        t += dt;

        printf("%.2e ", t);
        for (int i = 0; i < N_BODIES; i++) {
            printf("%.2e %.2e %.2e ", bodies[i].x, bodies[i].y, bodies[i].z);
        }
        printf("\n");
    }

    return 0;
}