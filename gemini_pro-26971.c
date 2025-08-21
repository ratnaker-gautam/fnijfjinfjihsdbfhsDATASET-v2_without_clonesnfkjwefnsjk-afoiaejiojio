//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: relaxed
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Planetary system simulation parameters
#define NUM_PLANETS 4
#define G 6.67e-11 // Gravitational constant

// Planet structure
typedef struct Planet {
    double mass; // Mass of the planet (kg)
    double radius; // Radius of the planet (m)
    double position[3]; // Position of the planet (m)
    double velocity[3]; // Velocity of the planet (m/s)
} Planet;

// Initialize the planets
void init_planets(Planet* planets) {
    // Sun
    planets[0].mass = 1.989e30; // kg
    planets[0].radius = 6.96e8; // m
    planets[0].position[0] = 0; // m
    planets[0].position[1] = 0; // m
    planets[0].position[2] = 0; // m
    planets[0].velocity[0] = 0; // m/s
    planets[0].velocity[1] = 0; // m/s
    planets[0].velocity[2] = 0; // m/s

    // Mercury
    planets[1].mass = 3.30e23; // kg
    planets[1].radius = 2.44e6; // m
    planets[1].position[0] = 5.79e10; // m
    planets[1].position[1] = 0; // m
    planets[1].position[2] = 0; // m
    planets[1].velocity[0] = 0; // m/s
    planets[1].velocity[1] = 4.74e4; // m/s
    planets[1].velocity[2] = 0; // m/s

    // Venus
    planets[2].mass = 4.87e24; // kg
    planets[2].radius = 6.05e6; // m
    planets[2].position[0] = 1.08e11; // m
    planets[2].position[1] = 0; // m
    planets[2].position[2] = 0; // m
    planets[2].velocity[0] = 0; // m/s
    planets[2].velocity[1] = 3.50e4; // m/s
    planets[2].velocity[2] = 0; // m/s

    // Earth
    planets[3].mass = 5.97e24; // kg
    planets[3].radius = 6.37e6; // m
    planets[3].position[0] = 1.50e11; // m
    planets[3].position[1] = 0; // m
    planets[3].position[2] = 0; // m
    planets[3].velocity[0] = 0; // m/s
    planets[3].velocity[1] = 2.98e4; // m/s
    planets[3].velocity[2] = 0; // m/s
}

// Calculate the gravitational force between two planets
void calc_grav_force(Planet* p1, Planet* p2, double* force) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double dz = p2->position[2] - p1->position[2];
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1->mass * p2->mass / (r*r);
    force[0] = f * dx / r;
    force[1] = f * dy / r;
    force[2] = f * dz / r;
}

// Update the velocities and positions of the planets
void update_planets(Planet* planets, double dt) {
    // Calculate the gravitational forces between all pairs of planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            double force[3];
            calc_grav_force(&planets[i], &planets[j], force);
            // Update the velocities of the planets
            planets[i].velocity[0] += force[0] * dt / planets[i].mass;
            planets[i].velocity[1] += force[1] * dt / planets[i].mass;
            planets[i].velocity[2] += force[2] * dt / planets[i].mass;
            planets[j].velocity[0] -= force[0] * dt / planets[j].mass;
            planets[j].velocity[1] -= force[1] * dt / planets[j].mass;
            planets[j].velocity[2] -= force[2] * dt / planets[j].mass;
        }
    }

    // Update the positions of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].position[0] += planets[i].velocity[0] * dt;
        planets[i].position[1] += planets[i].velocity[1] * dt;
        planets[i].position[2] += planets[i].velocity[2] * dt;
    }
}

// Print the positions of the planets
void print_planets(Planet* planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].position[0], planets[i].position[1], planets[i].position[2]);
    }
}

int main() {
    // Initialize the planets
    Planet planets[NUM_PLANETS];
    init_planets(planets);

    // Set the time step
    double dt = 3600; // 1 hour

    // Simulate the planetary system for 1 year
    for (int i = 0; i < 365 * 24; i++) {
        // Update the velocities and positions of the planets
        update_planets(planets, dt);

        // Print the positions of the planets
        if (i % 24 == 0) {
            print_planets(planets);
        }
    }

    return 0;
}