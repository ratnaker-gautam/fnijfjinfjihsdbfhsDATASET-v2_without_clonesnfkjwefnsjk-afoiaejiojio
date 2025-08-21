//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: optimized
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct Particle {
    double mass;
    double x;
    double y;
    double z;
    double ax;
    double ay;
    double az;
} Particle;

void calculate_forces(Particle *particle) {
    // Calculate the gravitational force acting on the particle
    double f_g = particle->mass * G;
    particle->ax = f_g * (particle->x / (particle->mass * particle->mass)) * particle->x;
    particle->ay = f_g * (particle->y / (particle->mass * particle->mass)) * particle->y;
    particle->az = f_g * (particle->z / (particle->mass * particle->mass)) * particle->z;
}

int main() {
    // Create an array of particles
    Particle particles[100];

    // Initialize the particles
    for (int i = 0; i < 100; i++) {
        particles[i].mass = 1.0;
        particles[i].x = i * 0.1;
        particles[i].y = i * 0.1;
        particles[i].z = i * 0.1;
        particles[i].ax = 0.0;
        particles[i].ay = 0.0;
        particles[i].az = 0.0;
    }

    // Calculate the forces acting on each particle
    for (int i = 0; i < 100; i++) {
        calculate_forces(&particles[i]);
    }

    // Print the forces acting on each particle
    for (int i = 0; i < 100; i++) {
        printf("Particle %d: ax = %.2lf, ay = %.2lf, az = %.2lf\n", i, particles[i].ax, particles[i].ay, particles[i].az);
    }

    return 0;
}