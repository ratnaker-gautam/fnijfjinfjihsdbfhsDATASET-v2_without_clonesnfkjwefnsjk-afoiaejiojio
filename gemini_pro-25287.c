//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant in m^3 kg^-1 s^-2
#define NUM_PLANETS 10 // Number of planets in the simulation
#define TIME_STEP 86400 // Time step in seconds (1 day)
#define SIMULATION_TIME 365 * 10 // Simulation time in seconds (10 years)

typedef struct Planet {
    double mass; // Mass in kg
    double radius; // Radius in m
    double x; // X-coordinate in m
    double y; // Y-coordinate in m
    double z; // Z-coordinate in m
    double vx; // X-component of velocity in m/s
    double vy; // Y-component of velocity in m/s
    double vz; // Z-component of velocity in m/s
} Planet;

// Array of planets
Planet planets[NUM_PLANETS];

// Function to calculate the gravitational force between two planets
void calculate_force(Planet *p1, Planet *p2) {

    // Calculate the distance between the two planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double force = G * p1->mass * p2->mass / (distance * distance);

    // Calculate the unit vector pointing from p1 to p2
    double ux = dx / distance;
    double uy = dy / distance;
    double uz = dz / distance;

    // Apply the force to p1 and p2
    p1->vx += force * ux / p1->mass;
    p1->vy += force * uy / p1->mass;
    p1->vz += force * uz / p1->mass;

    p2->vx -= force * ux / p2->mass;
    p2->vy -= force * uy / p2->mass;
    p2->vz -= force * uz / p2->mass;
}

// Function to update the positions and velocities of the planets
void update_planets() {

    // Calculate the force between each pair of planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            calculate_force(&planets[i], &planets[j]);
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
        planets[i].z += planets[i].vz * TIME_STEP;

    }
}

// Function to print the positions of the planets
void print_planets() {

    // Print the positions of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

}

int main() {

    // Initialize the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = 1e24; // Mass in kg
        planets[i].radius = 6.371e6; // Radius in m
        planets[i].x = 0.0; // X-coordinate in m
        planets[i].y = 0.0; // Y-coordinate in m
        planets[i].z = 0.0; // Z-coordinate in m
        planets[i].vx = 0.0; // X-component of velocity in m/s
        planets[i].vy = 0.0; // Y-component of velocity in m/s
        planets[i].vz = 0.0; // Z-component of velocity in m/s
    }

    // Simulate the planets
    for (int i = 0; i < SIMULATION_TIME; i++) {
        update_planets();
    }

    // Print the final positions of the planets
    print_planets();

    return 0;
}