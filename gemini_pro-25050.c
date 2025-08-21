//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun and the planets in Earth masses
#define MASS_SUN 1.0
#define MASS_MERCURY 0.055
#define MASS_VENUS 0.815
#define MASS_EARTH 1.0
#define MASS_MARS 0.107
#define MASS_JUPITER 317.8
#define MASS_SATURN 95.2
#define MASS_URANUS 14.5
#define MASS_NEPTUNE 17.1

// Define the gravitational constant
#define G 6.674e-11

// Define the time step
#define DT 0.001

// Define the number of planets
#define NUM_PLANETS 8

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
Planet planets[] = {
    {MASS_SUN, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {MASS_MERCURY, 0.387, 0.0, 0.0, 0.0, 12.44, 0.0},
    {MASS_VENUS, 0.723, 0.0, 0.0, 0.0, 7.86, 0.0},
    {MASS_EARTH, 1.0, 0.0, 0.0, 0.0, 6.32, 0.0},
    {MASS_MARS, 1.524, 0.0, 0.0, 0.0, 5.05, 0.0},
    {MASS_JUPITER, 5.203, 0.0, 0.0, 0.0, 4.39, 0.0},
    {MASS_SATURN, 9.539, 0.0, 0.0, 0.0, 3.27, 0.0},
    {MASS_URANUS, 19.19, 0.0, 0.0, 0.0, 2.44, 0.0},
    {MASS_NEPTUNE, 30.06, 0.0, 0.0, 0.0, 2.18, 0.0}
};

// Update the positions and velocities of the planets
void update_planets(Planet planets[], int num_planets, double dt) {
    // Calculate the gravitational force on each planet
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planets[i].mass * planets[j].mass / (r * r);
            planets[i].vx += f * dx / r * dt;
            planets[i].vy += f * dy / r * dt;
            planets[i].vz += f * dz / r * dt;
            planets[j].vx -= f * dx / r * dt;
            planets[j].vy -= f * dy / r * dt;
            planets[j].vz -= f * dz / r * dt;
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

// Print the positions and velocities of the planets
void print_planets(Planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f, %.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }
}

// Main function
int main() {
    // Update the planets for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        update_planets(planets, NUM_PLANETS, DT);
    }

    // Print the final positions and velocities of the planets
    print_planets(planets, NUM_PLANETS);

    return 0;
}