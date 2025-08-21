//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant.
#define G 6.674e-11

// Define the mass of the sun.
#define SUN_MASS 1.989e30

// Define the masses of the planets.
#define MERCURY_MASS 3.285e23
#define VENUS_MASS 4.867e24
#define EARTH_MASS 5.972e24
#define MARS_MASS 6.39e23
#define JUPITER_MASS 1.898e27
#define SATURN_MASS 5.684e26
#define URANUS_MASS 8.683e25
#define NEPTUNE_MASS 1.024e26

// Define the initial positions and velocities of the planets.
double planets[8][6] = {
    {0, 0, 0, 0, 0, 0}, // Sun
    {5.79e10, 0, 0, 0, 47.4e3, 0}, // Mercury
    {1.082e11, 0, 0, 0, 35.0e3, 0}, // Venus
    {1.496e11, 0, 0, 0, 30.0e3, 0}, // Earth
    {2.279e11, 0, 0, 0, 24.1e3, 0}, // Mars
    {7.783e11, 0, 0, 0, 13.1e3, 0}, // Jupiter
    {1.426e12, 0, 0, 0, 9.6e3, 0}, // Saturn
    {2.870e12, 0, 0, 0, 6.8e3, 0}  // Uranus
};

// Calculate the gravitational force between two planets.
void calculate_force(double *f, double *m1, double *m2, double *r) {
    double r_mag = sqrt(r[0]*r[0] + r[1]*r[1] + r[2]*r[2]);
    double f_mag = G * m1[0] * m2[0] / (r_mag * r_mag);
    f[0] = f_mag * r[0] / r_mag;
    f[1] = f_mag * r[1] / r_mag;
    f[2] = f_mag * r[2] / r_mag;
}

// Update the positions and velocities of the planets.
void update_positions(double dt) {
    for (int i = 1; i < 8; i++) {
        // Calculate the total force on the planet.
        double f[3] = {0, 0, 0};
        for (int j = 0; j < 8; j++) {
            if (i == j) {
                continue;
            }
            double r[3] = {planets[j][0] - planets[i][0], planets[j][1] - planets[i][1], planets[j][2] - planets[i][2]};
            calculate_force(f, &planets[i][3], &planets[j][3], r);
        }
        // Update the planet's position.
        planets[i][0] += planets[i][3] * dt;
        planets[i][1] += planets[i][4] * dt;
        planets[i][2] += planets[i][5] * dt;
        // Update the planet's velocity.
        planets[i][3] += f[0] * dt / planets[i][3];
        planets[i][4] += f[1] * dt / planets[i][3];
        planets[i][5] += f[2] * dt / planets[i][3];
    }
}

// Print the positions of the planets.
void print_positions() {
    for (int i = 1; i < 8; i++) {
        printf("%s:\t%.2e\t%.2e\t%.2e\n", planets[i][0], planets[i][1], planets[i][2]);
    }
}

int main() {
    // Set the time step.
    double dt = 1e3;
    // Simulate the solar system for 100 years.
    for (int i = 0; i < 100; i++) {
        update_positions(dt);
    }
    // Print the final positions of the planets.
    print_positions();
    return 0;
}