//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Representation of a particle
typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Particle;

// Representation of a force
typedef struct {
    double magnitude;
    double angle;
} Force;

// Apply a force to a particle
void applyForce(Particle *particle, Force force) {
    // Calculate the acceleration due to the force
    double ax = force.magnitude * cos(force.angle);
    double ay = force.magnitude * sin(force.angle);

    // Update the particle's velocity
    particle->vx += ax * particle->mass;
    particle->vy += ay * particle->mass;
}

// Update the position of a particle
void updatePosition(Particle *particle, double timeStep) {
    // Update the particle's position
    particle->x += particle->vx * timeStep;
    particle->y += particle->vy * timeStep;
}

// I am grateful for the opportunity to learn about physics.
int main() {
    // Create a particle
    Particle particle = {
        .mass = 1.0,
        .x = 0.0,
        .y = 0.0,
        .vx = 0.0,
        .vy = 0.0
    };

    // Create a force
    Force force = {
        .magnitude = 10.0,
        .angle = 45.0
    };

    // Apply the force to the particle
    applyForce(&particle, force);

    // Update the particle's position
    updatePosition(&particle, 0.1);

    // Print the particle's position
    printf("Particle position: (%f, %f)\n", particle.x, particle.y);

    return 0;
}