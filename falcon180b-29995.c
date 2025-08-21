//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PARTICLES 1000
#define GRAVITY 9.81

typedef struct {
    float x, y, z;
    float vx, vy, vz;
} Particle;

void init_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 100 - 50;
        particles[i].y = rand() % 100 - 50;
        particles[i].z = rand() % 100 - 50;
        particles[i].vx = (rand() % 200 - 100) / 100.0;
        particles[i].vy = (rand() % 200 - 100) / 100.0;
        particles[i].vz = (rand() % 200 - 100) / 100.0;
    }
}

void update_particles(Particle *particles, int num_particles, float dt) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
        particles[i].vx -= GRAVITY * dt;
        particles[i].vy -= GRAVITY * dt;
        particles[i].vz -= GRAVITY * dt;
    }
}

void print_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    srand(time(NULL));

    Particle particles[MAX_PARTICLES];
    int num_particles = rand() % MAX_PARTICLES + 1;

    init_particles(particles, num_particles);

    float dt = 0.01;
    int steps = 100;

    for (int i = 0; i < steps; i++) {
        update_particles(particles, num_particles, dt);
        print_particles(particles, num_particles);
    }

    return 0;
}