//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: safe
#include <stdio.h>
#include <math.h>

// Define the mass of the Sun (in kg)
#define SUN_MASS 1.989e30

// Define the masses of the planets (in kg)
#define MERCURY_MASS 3.302e23
#define VENUS_MASS 4.867e24
#define EARTH_MASS 5.972e24
#define MARS_MASS 6.417e23
#define JUPITER_MASS 1.899e27
#define SATURN_MASS 5.685e26
#define URANUS_MASS 8.683e25
#define NEPTUNE_MASS 1.024e26

// Define the gravitational constant (in m^3/kg/s^2)
#define G 6.674e-11

// Define the time step (in seconds)
#define DT 1000

// Define the number of time steps
#define NUM_STEPS 100000

// Define the initial positions and velocities of the planets (in m and m/s)
double planets[8][6] = {
    {0, 0, 0, 0, 0, 0}, // Sun
    {0, 5.79e10, 0, 1.24e4, 0, 0}, // Mercury
    {0, 1.082e11, 0, 7.28e3, 0, 0}, // Venus
    {0, 1.496e11, 0, 6.00e3, 0, 0}, // Earth
    {0, 2.279e11, 0, 4.71e3, 0, 0}, // Mars
    {0, 7.785e11, 0, 1.31e4, 0, 0}, // Jupiter
    {0, 1.433e12, 0, 9.69e3, 0, 0}, // Saturn
    {0, 2.872e12, 0, 6.80e3, 0, 0}, // Uranus
    {0, 4.495e12, 0, 5.43e3, 0, 0}  // Neptune
};

int main() {
    // Calculate the gravitational force between each pair of planets
    double forces[8][8];
    for (int i = 0; i < 8; i++) {
        for (int j = i + 1; j < 8; j++) {
            double dx = planets[j][0] - planets[i][0];
            double dy = planets[j][1] - planets[i][1];
            double dz = planets[j][2] - planets[i][2];
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            forces[i][j] = G * planets[i][3] * planets[j][3] / (r * r);
        }
    }

    // Update the positions and velocities of the planets
    for (int t = 0; t < NUM_STEPS; t++) {
        for (int i = 1; i < 8; i++) {
            // Calculate the acceleration of the planet
            double ax = 0;
            double ay = 0;
            double az = 0;
            for (int j = 0; j < 8; j++) {
                if (i != j) {
                    double dx = planets[j][0] - planets[i][0];
                    double dy = planets[j][1] - planets[i][1];
                    double dz = planets[j][2] - planets[i][2];
                    double r = sqrt(dx * dx + dy * dy + dz * dz);
                    ax += forces[i][j] * dx / r;
                    ay += forces[i][j] * dy / r;
                    az += forces[i][j] * dz / r;
                }
            }

            // Update the velocity of the planet
            planets[i][3] += ax * DT;
            planets[i][4] += ay * DT;
            planets[i][5] += az * DT;

            // Update the position of the planet
            planets[i][0] += planets[i][3] * DT;
            planets[i][1] += planets[i][4] * DT;
            planets[i][2] += planets[i][5] * DT;
        }
    }

    // Print the final positions and velocities of the planets
    for (int i = 1; i < 8; i++) {
        printf("Planet %d:\n", i);
        printf("Position: (%f, %f, %f) m\n", planets[i][0], planets[i][1], planets[i][2]);
        printf("Velocity: (%f, %f, %f) m/s\n", planets[i][3], planets[i][4], planets[i][5]);
        printf("\n");
    }

    return 0;
}