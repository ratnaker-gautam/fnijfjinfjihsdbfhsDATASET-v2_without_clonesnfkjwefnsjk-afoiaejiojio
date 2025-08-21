//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.674e-11 // Gravitational constant
#define DT 1 // Time step (seconds)
#define NUM_PLANETS 10

// Planet struct
typedef struct planet {
    double mass; // Mass (kg)
    double x; // Position (m)
    double y; // Position (m)
    double vx; // Velocity (m/s)
    double vy; // Velocity (m/s)
} planet;

// Function to calculate the gravitational force between two planets
void calculate_force(planet *p1, planet *p2) {
    // Calculate the distance between the planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);

    // Calculate the force between the planets
    double f = G * p1->mass * p2->mass / (r * r);

    // Calculate the direction of the force
    double fx = f * dx / r;
    double fy = f * dy / r;

    // Add the force to the first planet
    p1->vx += fx * DT / p1->mass;
    p1->vy += fy * DT / p1->mass;

    // Add the force to the second planet
    p2->vx -= fx * DT / p2->mass;
    p2->vy -= fy * DT / p2->mass;
}

// Function to update the positions and velocities of the planets
void update_planets(planet *planets, int num_planets) {
    // Calculate the forces between all pairs of planets
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            calculate_force(&planets[i], &planets[j]);
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
    }
}

// Function to print the positions of the planets
void print_planets(planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i, planets[i].x, planets[i].y);
    }
}

// Main function
int main() {
    // Initialize the planets
    planet planets[NUM_PLANETS];
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = 1e24; // Mass (kg)
        planets[i].x = i * 1e10; // Position (m)
        planets[i].y = 0; // Position (m)
        planets[i].vx = 0; // Velocity (m/s)
        planets[i].vy = 0; // Velocity (m/s)
    }

    // Simulate the planets for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        update_planets(planets, NUM_PLANETS);
    }

    // Print the positions of the planets
    print_planets(planets, NUM_PLANETS);

    return 0;
}