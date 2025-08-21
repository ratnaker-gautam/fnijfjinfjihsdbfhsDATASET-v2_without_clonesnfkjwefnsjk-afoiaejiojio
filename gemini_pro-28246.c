//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the time step
#define DT 100

// Define the number of planets
#define NUM_PLANETS 10

// Define the structure of a planet
typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

// Initialize the planets
Planet planets[NUM_PLANETS] = {
    {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {0.1, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {0.01, 2.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {0.001, 3.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {0.0001, 4.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {0.00001, 5.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {0.000001, 6.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {0.0000001, 7.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {0.00000001, 8.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {0.000000001, 9.0, 0.0, 0.0, 0.0, 0.0, 0.0},
};

// Update the positions and velocities of the planets
void update_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate the gravitational force on the planet
        double fx = 0.0;
        double fy = 0.0;
        double fz = 0.0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) continue;
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx*dx + dy*dy + dz*dz);
            fx += G * planets[i].mass * planets[j].mass * dx / (r*r*r);
            fy += G * planets[i].mass * planets[j].mass * dy / (r*r*r);
            fz += G * planets[i].mass * planets[j].mass * dz / (r*r*r);
        }

        // Update the planet's velocity
        planets[i].vx += fx * DT / planets[i].mass;
        planets[i].vy += fy * DT / planets[i].mass;
        planets[i].vz += fz * DT / planets[i].mass;

        // Update the planet's position
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

// Print the positions of the planets
void print_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
}

// Main function
int main() {
    // Update the planets for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        update_planets();
    }

    // Print the positions of the planets
    print_planets();

    return 0;
}