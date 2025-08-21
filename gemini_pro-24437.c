//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Particle struct
typedef struct {
    double x, y; // Position
    double vx, vy; // Velocity
    double m; // Mass
    double r; // Radius
} Particle;

// Gravitational constant
const double G = 6.674e-11;

// Calculate the force between two particles
void calculateForce(Particle *p1, Particle *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);

    // Calculate the force
    double f = G * p1->m * p2->m / (r * r);

    // Calculate the force vector
    double fx = f * dx / r;
    double fy = f * dy / r;

    // Apply the force to the particles
    p1->vx += fx / p1->m;
    p1->vy += fy / p1->m;
    p2->vx -= fx / p2->m;
    p2->vy -= fy / p2->m;
}

// Update the position of a particle
void updatePosition(Particle *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

// Main function
int main() {
    // Create two particles
    Particle p1 = {0, 0, 0, 0, 1};
    Particle p2 = {1, 0, 0, 0, 1};

    // Time step
    double dt = 0.01;

    // Simulation loop
    for (int i = 0; i < 1000; i++) {
        // Calculate the force between the particles
        calculateForce(&p1, &p2);

        // Update the position of the particles
        updatePosition(&p1, dt);
        updatePosition(&p2, dt);

        // Print the positions of the particles
        printf("%f %f %f %f\n", p1.x, p1.y, p2.x, p2.y);
    }

    return 0;
}