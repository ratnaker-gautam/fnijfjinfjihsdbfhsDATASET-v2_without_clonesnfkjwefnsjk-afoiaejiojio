//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the physical constants
#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define M_EARTH 5.972e24 // Mass of the Earth (kg)
#define R_EARTH 6.371e6 // Radius of the Earth (m)

// Define the structure of a particle
typedef struct {
    double mass; // Mass of the particle (kg)
    double x; // x-coordinate of the particle (m)
    double y; // y-coordinate of the particle (m)
    double z; // z-coordinate of the particle (m)
    double vx; // x-component of the particle's velocity (m/s)
    double vy; // y-component of the particle's velocity (m/s)
    double vz; // z-component of the particle's velocity (m/s)
} Particle;

// Define the function to calculate the gravitational force between two particles
void gravitational_force(Particle *particle1, Particle *particle2) {
    // Calculate the distance between the two particles
    double dx = particle2->x - particle1->x;
    double dy = particle2->y - particle1->y;
    double dz = particle2->z - particle1->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double force = (G * particle1->mass * particle2->mass) / (distance * distance);

    // Calculate the direction of the force
    double fx = force * dx / distance;
    double fy = force * dy / distance;
    double fz = force * dz / distance;

    // Apply the force to the two particles
    particle1->vx -= fx / particle1->mass;
    particle1->vy -= fy / particle1->mass;
    particle1->vz -= fz / particle1->mass;
    particle2->vx += fx / particle2->mass;
    particle2->vy += fy / particle2->mass;
    particle2->vz += fz / particle2->mass;
}

// Define the function to update the position and velocity of a particle
void update_particle(Particle *particle, double dt) {
    // Update the position
    particle->x += particle->vx * dt;
    particle->y += particle->vy * dt;
    particle->z += particle->vz * dt;

    // Update the velocity
    particle->vx += particle->x * 0.0001;
    particle->vy += particle->y * 0.0001;
    particle->vz += particle->z * 0.0001;
}

// Define the function to run the simulation
void run_simulation(Particle *particles, int num_particles, double dt, int num_steps) {
    // Loop over the simulation steps
    for (int i = 0; i < num_steps; i++) {
        // Calculate the gravitational force between all pairs of particles
        for (int j = 0; j < num_particles; j++) {
            for (int k = j + 1; k < num_particles; k++) {
                gravitational_force(&particles[j], &particles[k]);
            }
        }

        // Update the position and velocity of each particle
        for (int j = 0; j < num_particles; j++) {
            update_particle(&particles[j], dt);
        }
    }
}

// Define the main function
int main() {
    // Define the number of particles in the simulation
    int num_particles = 10;

    // Define the time step for the simulation
    double dt = 0.01;

    // Define the number of simulation steps
    int num_steps = 1000;

    // Create an array of particles
    Particle particles[num_particles];

    // Initialize the particles
    for (int i = 0; i < num_particles; i++) {
        particles[i].mass = 1.0e3; // Mass of the particle (kg)
        particles[i].x = i * 1.0e6; // x-coordinate of the particle (m)
        particles[i].y = 0.0; // y-coordinate of the particle (m)
        particles[i].z = 0.0; // z-coordinate of the particle (m)
        particles[i].vx = 0.0; // x-component of the particle's velocity (m/s)
        particles[i].vy = 0.0; // y-component of the particle's velocity (m/s)
        particles[i].vz = 0.0; // z-component of the particle's velocity (m/s)
    }

    // Run the simulation
    run_simulation(particles, num_particles, dt, num_steps);

    // Print the final positions of the particles
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}