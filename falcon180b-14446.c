//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double x, y, z;
    double vx, vy, vz;
} Particle;

void init_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 100;
        particles[i].y = rand() % 100;
        particles[i].z = rand() % 100;
        particles[i].vx = 0;
        particles[i].vy = 0;
        particles[i].vz = 0;
    }
}

void update_particles(Particle *particles, int num_particles, double dt) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].vx += (rand() % 10 - 5) * dt;
        particles[i].vy += (rand() % 10 - 5) * dt;
        particles[i].vz += (rand() % 10 - 5) * dt;
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void print_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

void simulate(int num_particles, double dt) {
    Particle particles[num_particles];
    init_particles(particles, num_particles);
    for (int i = 0; i < 100; i++) {
        update_particles(particles, num_particles, dt);
        print_particles(particles, num_particles);
        srand(time(NULL));
    }
}

int main() {
    int num_particles = 10;
    double dt = 0.1;
    srand(time(NULL));
    simulate(num_particles, dt);
    return 0;
}