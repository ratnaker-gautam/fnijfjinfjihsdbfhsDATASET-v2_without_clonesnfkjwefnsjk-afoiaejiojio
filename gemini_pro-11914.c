//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double radius;
    double x, y, z;
    double vx, vy, vz;
} Body;

#define N 1000
Body bodies[N];

void init_bodies() {
    for (int i = 0; i < N; i++) {
        bodies[i].mass = 1.0;
        bodies[i].radius = 0.01;
        bodies[i].x = 0.0;
        bodies[i].y = 0.0;
        bodies[i].z = 0.0;
        bodies[i].vx = 0.0;
        bodies[i].vy = 0.0;
        bodies[i].vz = 0.0;
    }
}

void update_bodies(double dt) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            double dx = bodies[i].x - bodies[j].x;
            double dy = bodies[i].y - bodies[j].y;
            double dz = bodies[i].z - bodies[j].z;
            double r2 = dx*dx + dy*dy + dz*dz;
            if (r2 < (bodies[i].radius + bodies[j].radius)*(bodies[i].radius + bodies[j].radius)) {
                // Collision!
                double m1 = bodies[i].mass;
                double m2 = bodies[j].mass;
                double v1x = bodies[i].vx;
                double v1y = bodies[i].vy;
                double v1z = bodies[i].vz;
                double v2x = bodies[j].vx;
                double v2y = bodies[j].vy;
                double v2z = bodies[j].vz;
                double nx = dx / sqrt(r2);
                double ny = dy / sqrt(r2);
                double nz = dz / sqrt(r2);
                double v1n = v1x*nx + v1y*ny + v1z*nz;
                double v2n = v2x*nx + v2y*ny + v2z*nz;
                double v1nt = (2*m2*v2n + v1n*(m1 - m2))/(m1 + m2);
                double v2nt = (2*m1*v1n + v2n*(m2 - m1))/(m1 + m2);
                bodies[i].vx = v1x + (v1nt - v1n)*nx;
                bodies[i].vy = v1y + (v1nt - v1n)*ny;
                bodies[i].vz = v1z + (v1nt - v1n)*nz;
                bodies[j].vx = v2x + (v2nt - v2n)*nx;
                bodies[j].vy = v2y + (v2nt - v2n)*ny;
                bodies[j].vz = v2z + (v2nt - v2n)*nz;
            } else {
                // No collision
                double G = 6.674e-11;
                double a = G * bodies[j].mass / r2;
                bodies[i].vx += a * dx * dt;
                bodies[i].vy += a * dy * dt;
                bodies[i].vz += a * dz * dt;
                a = G * bodies[i].mass / r2;
                bodies[j].vx -= a * dx * dt;
                bodies[j].vy -= a * dy * dt;
                bodies[j].vz -= a * dz * dt;
            }
        }
    }
    for (int i = 0; i < N; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

int main() {
    init_bodies();
    for (int i = 0; i < 10000; i++) {
        update_bodies(0.001);
    }
    return 0;
}