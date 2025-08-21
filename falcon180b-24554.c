//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_PARTICLES 1000
#define BOX_SIZE 100.0

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} Particle;

void init_particles(Particle* particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = (double)i / NUM_PARTICLES * BOX_SIZE;
        particles[i].y = 0.0;
        particles[i].z = 0.0;
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
        particles[i].vz = 0.0;
        particles[i].ax = 0.0;
        particles[i].ay = 0.0;
        particles[i].az = 0.0;
    }
}

void update_particles(Particle* particles, double dt) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vx += particles[i].ax * dt;
        particles[i].vy += particles[i].ay * dt;
        particles[i].vz += particles[i].az * dt;
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void apply_forces(Particle* particles) {
    int i, j;
    for (i = 0; i < NUM_PARTICLES; i++) {
        for (j = 0; j < NUM_PARTICLES; j++) {
            if (i!= j) {
                double r = sqrt(pow(particles[i].x - particles[j].x, 2.0) +
                                pow(particles[i].y - particles[j].y, 2.0) +
                                pow(particles[i].z - particles[j].z, 2.0));
                if (r < BOX_SIZE / 2.0) {
                    double f = (9.0 * pow(BOX_SIZE / r, 6.0)) / (BOX_SIZE * BOX_SIZE);
                    double dx = particles[j].x - particles[i].x;
                    double dy = particles[j].y - particles[i].y;
                    double dz = particles[j].z - particles[i].z;
                    double r2 = pow(r, 2.0);
                    particles[i].ax -= dx * f / r2;
                    particles[i].ay -= dy * f / r2;
                    particles[i].az -= dz * f / r2;
                    particles[j].ax += dx * f / r2;
                    particles[j].ay += dy * f / r2;
                    particles[j].az += dz * f / r2;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    double dt = 0.01;
    int num_steps = 100;

    for (int i = 0; i < num_steps; i++) {
        update_particles(particles, dt);
        apply_forces(particles);
    }

    return 0;
}