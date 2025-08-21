//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define dt 0.01 // Time step (s)

// Particle structure
typedef struct {
    double mass; // Mass (kg)
    double x; // x-coordinate (m)
    double y; // y-coordinate (m)
    double vx; // x-velocity (m/s)
    double vy; // y-velocity (m/s)
} Particle;

// Initialize a particle
void init_particle(Particle *p, double mass, double x, double y, double vx, double vy) {
    p->mass = mass;
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

// Calculate the force between two particles
void calc_force(Particle *p1, Particle *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);
    double force = G * p1->mass * p2->mass / (r * r);
    double theta = atan2(dy, dx);
    p1->vx -= force * cos(theta) * dt / p1->mass;
    p1->vy -= force * sin(theta) * dt / p1->mass;
    p2->vx += force * cos(theta) * dt / p2->mass;
    p2->vy += force * sin(theta) * dt / p2->mass;
}

// Update the position and velocity of a particle
void update_particle(Particle *p) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

// Main function
int main() {
    // Create an array of particles
    Particle particles[3];

    // Initialize the particles
    init_particle(&particles[0], 1000.0, 0.0, 0.0, 0.0, 0.0);
    init_particle(&particles[1], 1000.0, 2.0, 0.0, 0.0, 0.0);
    init_particle(&particles[2], 1000.0, 4.0, 0.0, 0.0, 0.0);

    // Run the simulation for 10000 time steps
    for (int i = 0; i < 10000; i++) {
        // Calculate the forces between all pairs of particles
        for (int j = 0; j < 3; j++) {
            for (int k = j + 1; k < 3; k++) {
                calc_force(&particles[j], &particles[k]);
            }
        }

        // Update the position and velocity of each particle
        for (int j = 0; j < 3; j++) {
            update_particle(&particles[j]);
        }
    }

    // Print the final positions of the particles
    for (int j = 0; j < 3; j++) {
        printf("Particle %d: (%.2f, %.2f)\n", j + 1, particles[j].x, particles[j].y);
    }

    return 0;
}