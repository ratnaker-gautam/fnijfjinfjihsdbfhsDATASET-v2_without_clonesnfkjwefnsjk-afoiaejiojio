//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a particle
typedef struct {
    double mass;
    double charge;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Particle;

// Function to calculate the force between two particles
void calculateForce(Particle *particle1, Particle *particle2) {
    // Calculate the distance between the two particles
    double dx = particle1->x - particle2->x;
    double dy = particle1->y - particle2->y;
    double dz = particle1->z - particle2->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the force between the two particles
    double force = (particle1->charge * particle2->charge) / (distance * distance);

    // Calculate the direction of the force
    double forcex = force * dx / distance;
    double forcey = force * dy / distance;
    double forcez = force * dz / distance;

    // Apply the force to the two particles
    particle1->vx += forcex / particle1->mass;
    particle1->vy += forcey / particle1->mass;
    particle1->vz += forcez / particle1->mass;
    particle2->vx -= forcex / particle2->mass;
    particle2->vy -= forcey / particle2->mass;
    particle2->vz -= forcez / particle2->mass;
}

// Function to update the position of a particle
void updatePosition(Particle *particle, double dt) {
    // Update the position of the particle
    particle->x += particle->vx * dt;
    particle->y += particle->vy * dt;
    particle->z += particle->vz * dt;
}

// Function to simulate the motion of a system of particles
void simulate(Particle *particles, int numParticles, double dt, int numSteps) {
    // Loop over the number of steps
    for (int i = 0; i < numSteps; i++) {
        // Calculate the force between each pair of particles
        for (int j = 0; j < numParticles; j++) {
            for (int k = j + 1; k < numParticles; k++) {
                calculateForce(&particles[j], &particles[k]);
            }
        }

        // Update the position of each particle
        for (int j = 0; j < numParticles; j++) {
            updatePosition(&particles[j], dt);
        }
    }
}

// Main function
int main() {
    // Create an array of particles
    Particle particles[10];

    // Initialize the particles
    for (int i = 0; i < 10; i++) {
        particles[i].mass = 1.0;
        particles[i].charge = 1.0;
        particles[i].x = (double)i;
        particles[i].y = 0.0;
        particles[i].z = 0.0;
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
        particles[i].vz = 0.0;
    }

    // Simulate the motion of the particles
    simulate(particles, 10, 0.01, 1000);

    // Print the final positions of the particles
    for (int i = 0; i < 10; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}