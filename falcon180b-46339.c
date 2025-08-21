//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

struct particle {
    double x, y, z, vx, vy, vz, mass;
};

void advance(struct particle *p, int n, double dt) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = p[j].x - p[i].x;
            double dy = p[j].y - p[i].y;
            double dz = p[j].z - p[i].z;
            double r = sqrt(dx*dx + dy*dy + dz*dz);
            double F = G * p[i].mass * p[j].mass / (r*r);
            p[i].vx -= F*dx/r;
            p[i].vy -= F*dy/r;
            p[i].vz -= F*dz/r;
            p[j].vx += F*dx/r;
            p[j].vy += F*dy/r;
            p[j].vz += F*dz/r;
        }
    }
    for (int i = 0; i < n; i++) {
        p[i].x += p[i].vx*dt;
        p[i].y += p[i].vy*dt;
        p[i].z += p[i].vz*dt;
    }
}

void output(struct particle *p, int n) {
    for (int i = 0; i < n; i++) {
        printf("%f %f %f\n", p[i].x, p[i].y, p[i].z);
    }
}

int main() {
    struct particle p[3];
    p[0].mass = 1.0;
    p[0].x = 0.0;
    p[0].y = 0.0;
    p[0].z = 0.0;
    p[0].vx = 0.0;
    p[0].vy = 0.0;
    p[0].vz = 0.0;
    p[1].mass = 1.0;
    p[1].x = 1.0;
    p[1].y = 0.0;
    p[1].z = 0.0;
    p[1].vx = 0.0;
    p[1].vy = 0.0;
    p[1].vz = 0.0;
    p[2].mass = 1.0;
    p[2].x = -1.0;
    p[2].y = 0.0;
    p[2].z = 0.0;
    p[2].vx = 0.0;
    p[2].vy = 0.0;
    p[2].vz = 0.0;

    int n = 3;
    double dt = 0.01;

    int i;
    for (i = 0; i < 100; i++) {
        advance(p, n, dt);
        output(p, n);
    }

    return 0;
}