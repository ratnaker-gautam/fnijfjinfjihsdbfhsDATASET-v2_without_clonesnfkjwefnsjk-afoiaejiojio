//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a particle
typedef struct {
    double mass;             // Mass of the particle (kg)
    double radius;           // Radius of the particle (m)
    double position[3];      // Position of the particle (m)
    double velocity[3];      // Velocity of the particle (m/s)
    double acceleration[3];  // Acceleration of the particle (m/s^2)
} Particle;

// Function to initialize a particle
void initializeParticle(Particle *particle, double mass, double radius, double position[3], double velocity[3]) {
    particle->mass = mass;
    particle->radius = radius;
    for (int i = 0; i < 3; i++) {
        particle->position[i] = position[i];
        particle->velocity[i] = velocity[i];
        particle->acceleration[i] = 0.0;
    }
}

// Function to update the position of a particle based on its velocity
void updatePosition(Particle *particle, double dt) {
    for (int i = 0; i < 3; i++) {
        particle->position[i] += particle->velocity[i] * dt;
    }
}

// Function to calculate the gravitational force between two particles
void calculateGravitationalForce(Particle *particle1, Particle *particle2, double G) {
    // Calculate the distance between the particles
    double dx = particle2->position[0] - particle1->position[0];
    double dy = particle2->position[1] - particle1->position[1];
    double dz = particle2->position[2] - particle1->position[2];
    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double force = G * particle1->mass * particle2->mass / (distance * distance);

    // Calculate the direction of the force
    double unitVector[3];
    unitVector[0] = dx / distance;
    unitVector[1] = dy / distance;
    unitVector[2] = dz / distance;

    // Apply the force to the particles
    for (int i = 0; i < 3; i++) {
        particle1->acceleration[i] += force * unitVector[i] / particle1->mass;
        particle2->acceleration[i] -= force * unitVector[i] / particle2->mass;
    }
}

// Function to update the velocity of a particle based on its acceleration
void updateVelocity(Particle *particle, double dt) {
    for (int i = 0; i < 3; i++) {
        particle->velocity[i] += particle->acceleration[i] * dt;
    }
}

// Function to main program
int main() {
    // Define the gravitational constant
    const double G = 6.674e-11; // N m^2 kg^-2

    // Define the number of particles
    const int numParticles = 10;

    // Define the time step
    const double dt = 0.01; // s

    // Create an array of particles
    Particle particles[numParticles];

    // Initialize the particles
    for (int i = 0; i < numParticles; i++) {
        // Initialize the mass and radius of the particle
        double mass = 1.0; // kg
        double radius = 0.1; // m

        // Initialize the position of the particle
        double position[3];
        position[0] = i * 1.0; // m
        position[1] = 0.0; // m
        position[2] = 0.0; // m

        // Initialize the velocity of the particle
        double velocity[3];
        velocity[0] = 0.0; // m/s
        velocity[1] = 0.0; // m/s
        velocity[2] = 0.0; // m/s

        // Initialize the particle
        initializeParticle(&particles[i], mass, radius, position, velocity);
    }

    // Main simulation loop
    for (int t = 0; t < 1000; t++) {
        // Calculate the gravitational forces between the particles
        for (int i = 0; i < numParticles; i++) {
            for (int j = i + 1; j < numParticles; j++) {
                calculateGravitationalForce(&particles[i], &particles[j], G);
            }
        }

        // Update the velocities of the particles
        for (int i = 0; i < numParticles; i++) {
            updateVelocity(&particles[i], dt);
        }

        // Update the positions of the particles
        for (int i = 0; i < numParticles; i++) {
            updatePosition(&particles[i], dt);
        }
    }

    // Print the positions of the particles
    for (int i = 0; i < numParticles; i++) {
        printf("Particle %d:\n", i);
        printf("  Position: (%f, %f, %f)\n", particles[i].position[0], particles[i].position[1], particles[i].position[2]);
        printf("  Velocity: (%f, %f, %f)\n", particles[i].velocity[0], particles[i].velocity[1], particles[i].velocity[2]);
        printf("  Acceleration: (%f, %f, %f)\n", particles[i].acceleration[0], particles[i].acceleration[1], particles[i].acceleration[2]);
        printf("\n");
    }

    return 0;
}