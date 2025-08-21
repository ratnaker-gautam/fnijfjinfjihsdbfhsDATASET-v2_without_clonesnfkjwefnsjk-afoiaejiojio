//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PARTICLES 10000
#define G 6.674e-11

typedef struct {
    double x, y, z, vx, vy, vz, mass;
} particle_t;

particle_t particles[MAX_PARTICLES];
int num_particles = 0;

void add_particle(double x, double y, double z, double mass) {
    if (num_particles >= MAX_PARTICLES) {
        printf("Error: Maximum number of particles reached.\n");
        exit(1);
    }
    particles[num_particles] = (particle_t) {
       .x = x,
       .y = y,
       .z = z,
       .vx = 0,
       .vy = 0,
       .vz = 0,
       .mass = mass
    };
    num_particles++;
}

void calculate_forces(double dt) {
    for (int i = 0; i < num_particles; i++) {
        for (int j = i + 1; j < num_particles; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double dz = particles[j].z - particles[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double force_magnitude = G * particles[i].mass * particles[j].mass / pow(r, 2);
            double force_x = dx * force_magnitude / r;
            double force_y = dy * force_magnitude / r;
            double force_z = dz * force_magnitude / r;
            particles[i].vx -= force_x * dt;
            particles[i].vy -= force_y * dt;
            particles[i].vz -= force_z * dt;
            particles[j].vx += force_x * dt;
            particles[j].vy += force_y * dt;
            particles[j].vz += force_z * dt;
        }
    }
}

void update_positions(double dt) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

int main() {
    add_particle(0, 0, 0, 1);
    add_particle(1, 0, 0, 1);
    while (1) {
        calculate_forces(0.001);
        update_positions(0.001);
    }
    return 0;
}