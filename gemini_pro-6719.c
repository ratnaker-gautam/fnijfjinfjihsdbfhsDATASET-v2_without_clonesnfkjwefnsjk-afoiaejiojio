//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the masses of the planets (in Earth masses)
#define SUN_MASS 332946.0
#define MERCURY_MASS 0.0553
#define VENUS_MASS 0.815
#define EARTH_MASS 1.0
#define MARS_MASS 0.107
#define JUPITER_MASS 317.8
#define SATURN_MASS 95.15
#define URANUS_MASS 14.54
#define NEPTUNE_MASS 17.14

// Define the gravitational constant (in AU^3 / (Earth mass * day^2))
#define G 0.0002959122082855911

// Define the time step (in days)
#define DT 0.001

// Define the number of planets
#define NUM_PLANETS 9

// Define the planet structure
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
    {SUN_MASS, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {MERCURY_MASS, 0.39, 0.0, 0.0, 0.0, 12.44, 0.0},
    {VENUS_MASS, 0.72, 0.0, 0.0, 0.0, 7.28, 0.0},
    {EARTH_MASS, 1.0, 0.0, 0.0, 0.0, 3.0, 0.0},
    {MARS_MASS, 1.52, 0.0, 0.0, 0.0, 1.88, 0.0},
    {JUPITER_MASS, 5.2, 0.0, 0.0, 0.0, 0.47, 0.0},
    {SATURN_MASS, 9.54, 0.0, 0.0, 0.0, 0.32, 0.0},
    {URANUS_MASS, 19.22, 0.0, 0.0, 0.0, 0.24, 0.0},
    {NEPTUNE_MASS, 30.11, 0.0, 0.0, 0.0, 0.18, 0.0}
};

// Update the positions and velocities of the planets
void update_planets(Planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        // Calculate the acceleration of the planet
        double ax = 0.0;
        double ay = 0.0;
        double az = 0.0;
        for (int j = 0; j < num_planets; j++) {
            if (i == j) {
                continue;
            }
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planets[i].mass * planets[j].mass / (r * r * r);
            ax += f * dx / r;
            ay += f * dy / r;
            az += f * dz / r;
        }

        // Update the velocity of the planet
        planets[i].vx += ax * dt;
        planets[i].vy += ay * dt;
        planets[i].vz += az * dt;

        // Update the position of the planet
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

// Print the positions of the planets
void print_planets(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("%f %f %f\n", planets[i].x, planets[i].y, planets[i].z);
    }
}

// Main function
int main() {
    // Update the planets for 10000 time steps
    for (int i = 0; i < 10000; i++) {
        update_planets(planets, NUM_PLANETS, DT);
    }

    // Print the positions of the planets
    print_planets(planets, NUM_PLANETS);

    return 0;
}