//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
const double G = 6.674e-11; // N m^2 / kg^2

// Structure to represent a particle
typedef struct {
    double mass; // kg
    double x;    // m
    double y;    // m
    double vx;   // m/s
    double vy;   // m/s
    double fx;   // N
    double fy;   // N
} Particle;

// Function to calculate the force between two particles
void calculateForce(Particle *p1, Particle *p2) {
    // Calculate the distance between the particles
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);

    // Calculate the force between the particles
    double force = G * p1->mass * p2->mass / (r * r);

    // Calculate the direction of the force
    double theta = atan2(dy, dx);

    // Apply the force to the particles
    p1->fx += force * cos(theta);
    p1->fy += force * sin(theta);
    p2->fx += -force * cos(theta);
    p2->fy += -force * sin(theta);
}

// Function to update the position and velocity of a particle
void updateParticle(Particle *p, double dt) {
    // Update the position of the particle
    p->x += p->vx * dt;
    p->y += p->vy * dt;

    // Update the velocity of the particle
    p->vx += p->fx / p->mass * dt;
    p->vy += p->fy / p->mass * dt;

    // Reset the forces on the particle
    p->fx = 0;
    p->fy = 0;
}

// Main function
int main() {
    // Create an array of particles
    Particle particles[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0},
        {1.0, 1.0, 0.0, 0.0, 0.0},
        {1.0, -1.0, 0.0, 0.0, 0.0}
    };

    // Set the time step
    double dt = 0.01;

    // Run the simulation for a number of time steps
    for (int i = 0; i < 1000; i++) {
        // Calculate the forces between the particles
        for (int j = 0; j < 3; j++) {
            for (int k = j + 1; k < 3; k++) {
                calculateForce(&particles[j], &particles[k]);
            }
        }

        // Update the position and velocity of the particles
        for (int j = 0; j < 3; j++) {
            updateParticle(&particles[j], dt);
        }

        // Print the positions of the particles
        printf("Positions:\n");
        for (int j = 0; j < 3; j++) {
            printf("Particle %d: (%f, %f)\n", j + 1, particles[j].x, particles[j].y);
        }

        // Print a newline
        printf("\n");
    }

    return 0;
}