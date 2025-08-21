//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: Ada Lovelace
// C Simulation of the Solar System
#include <stdio.h>
#include <math.h>

// Define constants
const double M_EARTH = 5.972e24; // Earth mass in kg
const double M_SUN = 1.989e30; // Sun mass in kg
const double AU = 1.496e11; // Astronomical unit in meters
const double G = 6.67430e-11; // Gravitational constant in m^3/kg/s^2

int main() {
    // Define planets and their initial positions
    double planets[6][3] = {
        {0.0, 0.0, 0.0},
        {1.0, 0.0, 0.0},
        {2.0, 0.0, 0.0},
        {3.0, 0.0, 0.0},
        {4.0, 0.0, 0.0},
        {5.0, 0.0, 0.0}
    };

    // Calculate planet masses
    double planetMasses[6] = {
        5.972e24, // Earth
        5.972e24, // Venus
        5.972e24, // Mars
        5.972e24, // Jupiter
        5.972e24, // Saturn
        5.972e24  // Uranus
    };

    // Calculate initial velocities
    double initialVelocities[6][3] = {
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0}
    };

    // Calculate initial positions and velocities
    for (int i = 0; i < 6; i++) {
        planets[i][0] = sqrt(M_EARTH / planetMasses[i]) * AU; // Calculate initial position using gravitational constant and planet mass
        planets[i][1] = sqrt(M_SUN / M_EARTH) * planets[i][0] * planets[i][0] / AU; // Calculate initial velocity using gravitational constant and planet mass
    }

    // Calculate gravitational forces
    double forces[6][3] = {
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0}
    };
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            if (i!= j) {
                double distance = sqrt(pow(planets[i][0] - planets[j][0], 2) + pow(planets[i][1] - planets[j][1], 2) + pow(planets[i][2] - planets[j][2], 2));
                forces[i][0] += -G * planetMasses[j] * planets[j][0] / distance;
                forces[i][1] += -G * planetMasses[j] * planets[j][1] / distance;
                forces[i][2] += -G * planetMasses[j] * planets[j][2] / distance;
            }
        }
    }

    // Update positions and velocities using forces
    for (int i = 0; i < 6; i++) {
        double newVelocity[3] = {0.0, 0.0, 0.0};
        for (int j = 0; j < 3; j++) {
            newVelocity[j] = forces[i][j] / planetMasses[i];
        }
        planets[i][0] += initialVelocities[i][0] + initialVelocities[i][0] * 0.1;
        planets[i][1] += initialVelocities[i][1] + initialVelocities[i][1] * 0.1;
        planets[i][2] += initialVelocities[i][2] + initialVelocities[i][2] * 0.1;
    }

    // Output positions
    printf("Planet positions:\n");
    for (int i = 0; i < 6; i++) {
        printf("Planet %d: (%lf, %lf, %lf)\n", i + 1, planets[i][0], planets[i][1], planets[i][2]);
    }

    // Output velocities
    printf("Planet velocities:\n");
    for (int i = 0; i < 6; i++) {
        printf("Planet %d: (%lf, %lf, %lf)\n", i + 1, planets[i][0], planets[i][1], planets[i][2]);
    }

    return 0;
}