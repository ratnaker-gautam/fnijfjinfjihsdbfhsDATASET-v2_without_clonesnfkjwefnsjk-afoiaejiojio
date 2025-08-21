//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PARTICLES 10000
#define MAX_STEPS 10000
#define GRAVITY 9.81

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Particle;

void init_particles(Particle *particles, int num_particles) {
    srand(time(NULL));
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 100;
        particles[i].y = rand() % 100;
        particles[i].z = rand() % 100;
        particles[i].vx = (rand() % 10) - 5;
        particles[i].vy = (rand() % 10) - 5;
        particles[i].vz = (rand() % 10) - 5;
        particles[i].ax = 0;
        particles[i].ay = 0;
        particles[i].az = 0;
        particles[i].mass = rand() % 10 + 1;
    }
}

void calculate_forces(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        for (int j = 0; j < num_particles; j++) {
            if (i!= j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dz = particles[j].z - particles[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = GRAVITY * particles[i].mass * particles[j].mass / (r * r);
                particles[i].ax += dx * f;
                particles[i].ay += dy * f;
                particles[i].az += dz * f;
                particles[j].ax -= dx * f;
                particles[j].ay -= dy * f;
                particles[j].az -= dz * f;
            }
        }
    }
}

void update_velocities(Particle *particles, int num_particles, double dt) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].vx += particles[i].ax * dt;
        particles[i].vy += particles[i].ay * dt;
        particles[i].vz += particles[i].az * dt;
    }
}

void update_positions(Particle *particles, int num_particles, double dt) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void print_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f, %f) mass: %f\n", i, particles[i].x, particles[i].y, particles[i].z, particles[i].mass);
    }
}

int main() {
    int num_particles = 10;
    Particle particles[MAX_PARTICLES];
    init_particles(particles, num_particles);

    int steps = 0;
    while (steps < MAX_STEPS) {
        calculate_forces(particles, num_particles);
        update_velocities(particles, num_particles, 0.01);
        update_positions(particles, num_particles, 0.01);
        steps++;
    }

    print_particles(particles, num_particles);

    return 0;
}