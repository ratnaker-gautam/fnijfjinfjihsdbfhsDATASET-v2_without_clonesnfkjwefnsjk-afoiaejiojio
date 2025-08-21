//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.674e-11 // Gravitational constant
#define DT 1000 // Time step (in seconds)
#define NUM_PLANETS 10 // Number of planets

// Planet struct
typedef struct {
    double mass; // Mass (in kilograms)
    double x; // X-coordinate (in meters)
    double y; // Y-coordinate (in meters)
    double vx; // X-velocity (in meters per second)
    double vy; // Y-velocity (in meters per second)
    double ax; // X-acceleration (in meters per second squared)
    double ay; // Y-acceleration (in meters per second squared)
} Planet;

// Function to calculate the force between two planets
void calculate_force(Planet *p1, Planet *p2) {
    // Calculate the distance between the planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);

    // Calculate the force
    double f = G * p1->mass * p2->mass / (r * r);

    // Calculate the acceleration on each planet
    p1->ax += f * dx / r;
    p1->ay += f * dy / r;
    p2->ax -= f * dx / r;
    p2->ay -= f * dy / r;
}

// Function to update the position and velocity of a planet
void update_planet(Planet *p) {
    // Update the position
    p->x += p->vx * DT;
    p->y += p->vy * DT;

    // Update the velocity
    p->vx += p->ax * DT;
    p->vy += p->ay * DT;

    // Reset the acceleration
    p->ax = 0;
    p->ay = 0;
}

// Function to simulate the planets
void simulate_planets(Planet *planets, int num_planets) {
    // Calculate the force between each pair of planets
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            calculate_force(&planets[i], &planets[j]);
        }
    }

    // Update the position and velocity of each planet
    for (int i = 0; i < num_planets; i++) {
        update_planet(&planets[i]);
    }
}

// Function to print the planets
void print_planets(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%f, %f)\n", i, planets[i].x, planets[i].y);
    }
}

// Main function
int main() {
    // Initialize the planets
    Planet planets[NUM_PLANETS];
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = rand() % 1000000000; // Random mass
        planets[i].x = rand() % 1000000000; // Random X-coordinate
        planets[i].y = rand() % 1000000000; // Random Y-coordinate
        planets[i].vx = 0; // Initial X-velocity
        planets[i].vy = 0; // Initial Y-velocity
    }

    // Simulate the planets for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        simulate_planets(planets, NUM_PLANETS);
    }

    // Print the planets
    print_planets(planets, NUM_PLANETS);

    return 0;
}