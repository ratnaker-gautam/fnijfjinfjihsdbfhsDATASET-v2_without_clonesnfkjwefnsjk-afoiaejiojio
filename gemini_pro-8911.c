//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a planet
typedef struct {
    double mass;     // Mass of the planet in kilograms
    double radius;   // Radius of the planet in meters
    double x;        // X-coordinate of the planet's center in meters
    double y;        // Y-coordinate of the planet's center in meters
    double vx;       // X-component of the planet's velocity in meters per second
    double vy;       // Y-component of the planet's velocity in meters per second
} Planet;

// Function to calculate the gravitational force between two planets
void calculate_gravitational_force(Planet *planet1, Planet *planet2) {
    // Calculate the distance between the centers of the two planets
    double dx = planet2->x - planet1->x;
    double dy = planet2->y - planet1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the gravitational force
    double force = (6.674e-11) * planet1->mass * planet2->mass / (distance * distance);

    // Calculate the unit vector pointing from planet1 to planet2
    double unit_vector_x = dx / distance;
    double unit_vector_y = dy / distance;

    // Apply the gravitational force to planet1
    planet1->vx += force * unit_vector_x / planet1->mass;
    planet1->vy += force * unit_vector_y / planet1->mass;

    // Apply the gravitational force to planet2
    planet2->vx -= force * unit_vector_x / planet2->mass;
    planet2->vy -= force * unit_vector_y / planet2->mass;
}

// Function to update the positions and velocities of all the planets
void update_planets(Planet *planets, int num_planets, double dt) {
    // Calculate the gravitational force between all pairs of planets
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            calculate_gravitational_force(&planets[i], &planets[j]);
        }
    }

    // Update the positions and velocities of all the planets
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Function to print the positions and velocities of all the planets
void print_planets(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f) (%.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    // Define the planets
    Planet planets[] = {
        {1e24, 6.371e6, 0, 0, 0, 0},  // Earth
        {1.899e27, 6.991e7, 1.5e11, 0, 0, 30000},  // Jupiter
        {5.685e26, 6.027e6, 2.5e11, 0, 0, 20000},  // Saturn
        {8.683e25, 5.823e6, 3.5e11, 0, 0, 15000},  // Uranus
        {1.024e26, 5.911e6, 4.5e11, 0, 0, 10000}   // Neptune
    };

    // Set the time step
    double dt = 1000;

    // Simulate the planets for 10000 time steps
    for (int i = 0; i < 10000; i++) {
        update_planets(planets, sizeof(planets) / sizeof(Planet), dt);
    }

    // Print the final positions and velocities of the planets
    print_planets(planets, sizeof(planets) / sizeof(Planet));

    return 0;
}