//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.67408e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the number of planets
#define NUM_PLANETS 10

// Define the planet struct
typedef struct {
    double mass;
    double radius;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

// Initialize the planets
Planet planets[] = {
    { 1.0e24, 6.371e6, 0.0, 0.0, 0.0, 0.0 }, // Earth
    { 1.899e27, 6.9911e8, 1.5e11, 0.0, 0.0, 12000.0 }, // Jupiter
    { 5.685e26, 5.243e8, 7.0e10, 0.0, 0.0, 9000.0 }, // Saturn
    { 8.683e25, 4.823e7, 1.0e11, 0.0, 0.0, 6000.0 }, // Uranus
    { 1.024e26, 5.112e7, 1.5e11, 0.0, 0.0, 5000.0 }, // Neptune
    { 3.302e23, 6.052e6, 2.0e11, 0.0, 0.0, 4000.0 }, // Mars
    { 4.869e24, 6.027e6, 2.5e11, 0.0, 0.0, 3000.0 }, // Venus
    { 3.30e22, 2.440e6, 3.0e11, 0.0, 0.0, 2000.0 }, // Mercury
    { 1.90e27, 1.164e9, 4.0e11, 0.0, 0.0, 1000.0 }, // Sun
    { 7.35e22, 1.711e6, 4.5e11, 0.0, 0.0, 500.0 } // Moon
};

// Update the positions and velocities of the planets
void update_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate the force on the planet
        double fx = 0.0;
        double fy = 0.0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) continue;
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx*dx + dy*dy);
            double f = G * planets[i].mass * planets[j].mass / (r*r);
            fx += f * dx / r;
            fy += f * dy / r;
        }

        // Update the planet's position
        planets[i].x += planets[i].vx * 86400;
        planets[i].y += planets[i].vy * 86400;

        // Update the planet's velocity
        planets[i].vx += fx / planets[i].mass;
        planets[i].vy += fy / planets[i].mass;
    }
}

// Draw the planets
void draw_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Draw the planet
        printf("Planet %d: (%.2lf, %.2lf)\n", i, planets[i].x, planets[i].y);
    }
}

// Main function
int main() {
    // Update the planets for 10 days
    for (int i = 0; i < 10; i++) {
        update_planets();
    }

    // Draw the planets
    draw_planets();

    return 0;
}