//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11
#define PI 3.14159265358979323846

// Define particle structure
typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double m;
} Particle;

// Initialize particle
void init_particle(Particle *p, double x, double y, double z, double vx, double vy, double vz, double m) {
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = vx;
    p->vy = vy;
    p->vz = vz;
    p->m = m;
}

// Calculate force between two particles
void calc_force(Particle *p1, Particle *p2, double *fx, double *fy, double *fz) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1->m * p2->m / (r*r);
    *fx = f * dx / r;
    *fy = f * dy / r;
    *fz = f * dz / r;
}

// Update position and velocity of particle
void update_particle(Particle *p, double dt) {
    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->vz += p->az * dt;
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

// Main simulation loop
void simulate(int n, Particle *particles) {
    double dt = 0.01;
    for (int i = 0; i < n; i++) {
        for (int j = i+1; j < n; j++) {
            calc_force(&particles[i], &particles[j], &particles[i].ax, &particles[i].ay, &particles[i].az);
            calc_force(&particles[j], &particles[i], &particles[j].ax, &particles[j].ay, &particles[j].az);
        }
        update_particle(&particles[i], dt);
    }
}

int main() {
    int n = 10;
    Particle particles[n];
    for (int i = 0; i < n; i++) {
        init_particle(&particles[i], 0, 0, 0, 0, 0, 0, 1);
    }
    simulate(n, particles);
    return 0;
}