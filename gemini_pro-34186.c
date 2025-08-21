//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define G 6.674e-11 // Gravitational constant

// Define a planet struct
typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

// Calculate the force between two planets
void calculateForce(Planet *p1, Planet *p2) {
    // Calculate the distance between the planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);

    // Calculate the force
    double force = G * p1->mass * p2->mass / (r * r);

    // Calculate the direction of the force
    double theta = atan2(dy, dx);

    // Apply the force to the first planet
    p1->vx += force * cos(theta) / p1->mass;
    p1->vy += force * sin(theta) / p1->mass;

    // Apply the force to the second planet
    p2->vx -= force * cos(theta) / p2->mass;
    p2->vy -= force * sin(theta) / p2->mass;
}

// Update the position and velocity of a planet
void updatePlanet(Planet *p, double dt) {
    // Update the position
    p->x += p->vx * dt;
    p->y += p->vy * dt;

    // Update the velocity
    p->vx += (p->vx * p->vx * dt) / 1000000;
    p->vy += (p->vy * p->vy * dt) / 1000000;
}

// Main function
int main() {
    // Create an array of planets
    Planet planets[] = {
        {1.989e30, 0, 0, 0, 0}, // Sun
        {5.972e24, 1.5e11, 0, 0, 30000}, // Earth
        {6.419e23, 1.5e8, 0, 0, 9000}, // Luna
        {0.33e24, 2.5e8, 0, 0, 12000}, // Mars
    };

    // Set the timestep
    double dt = 1000;

    // Run the simulation for 1000 timesteps
    for (int i = 0; i < 1000; i++) {
        // Calculate the force between all pairs of planets
        for (int j = 0; j < 4; j++) {
            for (int k = j + 1; k < 4; k++) {
                calculateForce(&planets[j], &planets[k]);
            }
        }

        // Update the position and velocity of all planets
        for (int j = 0; j < 4; j++) {
            updatePlanet(&planets[j], dt);
        }
    }

    // Print the final positions of the planets
    for (int i = 0; i < 4; i++) {
        printf("Planet %d: x = %.2f, y = %.2f\n", i, planets[i].x, planets[i].y);
    }

    return 0;
}