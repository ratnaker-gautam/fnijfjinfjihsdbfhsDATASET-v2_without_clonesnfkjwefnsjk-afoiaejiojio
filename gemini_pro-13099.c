//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Planetary parameters
#define NUM_PLANETS 8
#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass;
    double radius;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

Planet planets[NUM_PLANETS] = {
    {1.989e30, 6.371e6, 0, 0, 0, 0},  // Sun
    {3.302e23, 2.440e6, 5.79e10, 0, 0, 12.22e3}, // Mercury
    {4.867e24, 6.052e6, 1.082e11, 0, 0, 10.74e3}, // Venus
    {5.972e24, 6.378e6, 1.50e11, 0, 0, 9.69e3},  // Earth
    {6.417e23, 3.396e6, 2.28e11, 0, 0, 8.52e3},  // Mars
    {1.899e27, 7.149e7, 7.78e11, 0, 0, 7.29e3},  // Jupiter
    {5.685e26, 6.027e7, 1.43e12, 0, 0, 6.80e3},  // Saturn
    {8.683e25, 2.536e7, 2.88e12, 0, 0, 6.19e3}   // Uranus
};

// Function to calculate the force between two planets
void calculate_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);
    double f = G * p1->mass * p2->mass / (r * r);
    p1->vx += f * dx / r;
    p1->vy += f * dy / r;
    p2->vx -= f * dx / r;
    p2->vy -= f * dy / r;
}

// Function to update the positions and velocities of the planets
void update_positions(double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            calculate_force(&planets[i], &planets[j]);
        }
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Function to print the positions of the planets
void print_positions() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%f, %f)\n", i + 1, planets[i].x, planets[i].y);
    }
}

int main() {
    // Initial conditions
    double dt = 1e3; // Time step
    double t = 0; // Time

    // Main simulation loop
    while (t < 1e8) {
        update_positions(dt);
        t += dt;
    }

    // Print the final positions of the planets
    print_positions();

    return 0;
}