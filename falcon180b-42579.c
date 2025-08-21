//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Structure for a planet
typedef struct {
    double mass; // Mass of the planet
    double x, y, z; // Position coordinates
    double vx, vy, vz; // Velocity coordinates
} Planet;

// Function to calculate gravitational force between two planets
void gravitational_force(Planet* planet1, Planet* planet2, double dt) {
    double dx = planet2->x - planet1->x;
    double dy = planet2->y - planet1->y;
    double dz = planet2->z - planet1->z;
    double distance = sqrt(dx*dx + dy*dy + dz*dz);

    double force_magnitude = G * planet1->mass * planet2->mass / (distance*distance);

    planet1->vx -= dx * force_magnitude * dt;
    planet1->vy -= dy * force_magnitude * dt;
    planet1->vz -= dz * force_magnitude * dt;

    planet2->vx += dx * force_magnitude * dt;
    planet2->vy += dy * force_magnitude * dt;
    planet2->vz += dz * force_magnitude * dt;
}

// Function to update position and velocity of a planet
void update_planet(Planet* planet, double dt) {
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
    planet->z += planet->vz * dt;
}

int main() {
    // Initialize planets
    Planet sun = {0, 0, 0, 0, 0, 0};
    Planet earth = {5.972e24, 1.496e11, 0, 0, 0, 0};

    // Set initial velocities
    earth.vx = 2.978e4;
    earth.vy = 0;
    earth.vz = 0;

    // Simulation parameters
    double dt = 86400; // 1 day
    int num_steps = 365*10; // Simulate for 10 years

    for (int i = 0; i < num_steps; i++) {
        // Calculate gravitational force between sun and earth
        gravitational_force(&sun, &earth, dt);

        // Update position and velocity of earth
        update_planet(&earth, dt);

        // Print current position of earth
        printf("Earth's position after %d days: (%f, %f, %f)\n", i+1, earth.x, earth.y, earth.z);
    }

    return 0;
}