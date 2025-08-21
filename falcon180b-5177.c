//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000 // number of particles
#define G 6.674e-11 // gravitational constant
#define PI 3.14159265358979323846

typedef struct {
    double x, y, z, vx, vy, vz, ax, ay, az, mass;
} particle;

void init_particles(particle* particles) {
    for (int i = 0; i < N; i++) {
        particles[i].x = rand() % 1000 - 500;
        particles[i].y = rand() % 1000 - 500;
        particles[i].z = rand() % 1000 - 500;
        particles[i].vx = 0;
        particles[i].vy = 0;
        particles[i].vz = 0;
        particles[i].ax = 0;
        particles[i].ay = 0;
        particles[i].az = 0;
        particles[i].mass = rand() % 1000;
    }
}

void update_acceleration(particle* particles, double dt) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i!= j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dz = particles[j].z - particles[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double f = G * particles[i].mass * particles[j].mass / r / r;
                particles[i].ax += f*dx/r;
                particles[i].ay += f*dy/r;
                particles[i].az += f*dz/r;
            }
        }
    }
}

void update_velocity(particle* particles, double dt) {
    for (int i = 0; i < N; i++) {
        particles[i].vx += particles[i].ax*dt;
        particles[i].vy += particles[i].ay*dt;
        particles[i].vz += particles[i].az*dt;
    }
}

void update_position(particle* particles, double dt) {
    for (int i = 0; i < N; i++) {
        particles[i].x += particles[i].vx*dt;
        particles[i].y += particles[i].vy*dt;
        particles[i].z += particles[i].vz*dt;
    }
}

void print_particles(particle* particles) {
    for (int i = 0; i < N; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    srand(time(NULL));
    particle particles[N];
    init_particles(particles);
    double dt = 0.01; // time step
    int steps = 1000; // number of simulation steps

    for (int i = 0; i < steps; i++) {
        update_acceleration(particles, dt);
        update_velocity(particles, dt);
        update_position(particles, dt);
        print_particles(particles);
    }

    return 0;
}