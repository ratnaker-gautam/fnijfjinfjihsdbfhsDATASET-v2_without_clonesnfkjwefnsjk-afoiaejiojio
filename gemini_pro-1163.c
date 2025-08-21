//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)
#define DT 1000 // Time step (s)

// Define the planet structure
typedef struct {
    double mass; // Mass (kg)
    double x; // Position (m)
    double y; // Position (m)
    double vx; // Velocity (m/s)
    double vy; // Velocity (m/s)
} Planet;

// Define the simulation function
void simulate(Planet *planets, int nPlanets, double time) {
    // Calculate the forces acting on each planet
    for (int i = 0; i < nPlanets; i++) {
        for (int j = i + 1; j < nPlanets; j++) {
            // Calculate the distance between the planets
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx * dx + dy * dy);

            // Calculate the force between the planets
            double f = G * planets[i].mass * planets[j].mass / (r * r);

            // Calculate the angle between the planets
            double theta = atan2(dy, dx);

            // Update the forces acting on the planets
            planets[i].vx += f * cos(theta) / planets[i].mass * DT;
            planets[i].vy += f * sin(theta) / planets[i].mass * DT;
            planets[j].vx -= f * cos(theta) / planets[j].mass * DT;
            planets[j].vy -= f * sin(theta) / planets[j].mass * DT;
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < nPlanets; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
    }
}

// Define the main function
int main() {
    // Define the planets
    Planet planets[] = {
        {1e24, 0, 0, 0, 0}, // Sun
        {5.972e24, 1.496e11, 0, 0, 30000}, // Earth
        {1.899e27, 2.279e11, 0, 0, 24000}, // Jupiter
        {5.685e26, 4.496e11, 0, 0, 13000}, // Saturn
        {8.683e25, 7.785e11, 0, 0, 9000}, // Uranus
        {1.024e26, 1.082e12, 0, 0, 6800}, // Neptune
    };

    // Define the simulation time
    double time = 1e8; // 100 years

    // Simulate the solar system
    simulate(planets, sizeof(planets) / sizeof(Planet), time);

    // Print the final positions of the planets
    for (int i = 0; i < sizeof(planets) / sizeof(Planet); i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i + 1, planets[i].x / 1e11, planets[i].y / 1e11);
    }

    return 0;
}