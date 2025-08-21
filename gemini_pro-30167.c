//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double mass;
} Planet;

const double G = 6.674e-11;
const double DT = 1e-4;

// Planets are initialized in order of increasing distance from the Sun
Planet planets[] = {
    {0, 0, 0, 0, 0, 0, 1.989e30}, // Sun
    {0.387e11, 0, 0, 0, -12.42e3, 0, 3.30e23}, // Mercury
    {0.723e11, 0, 0, 0, -10.2e3, 0, 4.86e24}, // Venus
    {1.082e11, 0, 0, 0, -9.69e3, 0, 5.97e24}, // Earth
    {1.524e11, 0, 0, 0, -10.7e3, 0, 0.642e24}, // Mars
    {2.48e11, 0, 0, 0, -10.9e3, 0, 1898e24}, // Jupiter
    {3.7e11, 0, 0, 0, -11.8e3, 0, 568e24}, // Saturn
    {30e11, 0, 0, 0, -10.7e3, 0, 86e24}, // Uranus
    {39.5e11, 0, 0, 0, -10.4e3, 0, 102e24}  // Neptune
};

int main() {
    // Calculate the force on each planet
    for (int i = 0; i < sizeof(planets) / sizeof(Planet); i++) {
        for (int j = i + 1; j < sizeof(planets) / sizeof(Planet); j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double dz = planets[i].z - planets[j].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planets[i].mass * planets[j].mass / (r * r);
            planets[i].vx -= f * dx / r * DT;
            planets[i].vy -= f * dy / r * DT;
            planets[i].vz -= f * dz / r * DT;
            planets[j].vx += f * dx / r * DT;
            planets[j].vy += f * dy / r * DT;
            planets[j].vz += f * dz / r * DT;
        }
    }

    // Update the positions of each planet
    for (int i = 0; i < sizeof(planets) / sizeof(Planet); i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }

    // Print the positions of each planet
    for (int i = 0; i < sizeof(planets) / sizeof(Planet); i++) {
        printf("Planet %d: (%.2e, %.2e, %.2e)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}