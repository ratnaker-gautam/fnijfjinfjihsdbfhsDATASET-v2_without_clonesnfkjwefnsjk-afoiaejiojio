//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11  // Gravitational constant
#define MASS_FACTOR 1e24  // Factor to scale planet masses up to make them easier to work with
#define RADIUS_FACTOR 1e8  // Factor to scale planet radii up to make them easier to visualize

typedef struct {
    double mass;  // Mass of the planet (kg)
    double radius;  // Radius of the planet (m)
    double position[3];  // Position of the planet (m)
    double velocity[3];  // Velocity of the planet (m/s)
} Planet;

int main() {
    // Initialize the planets
    Planet planets[] = {
        // Sun
        {1.989e30 * MASS_FACTOR, 6.957e8 * RADIUS_FACTOR, {0, 0, 0}, {0, 0, 0}},
        // Earth
        {5.972e24 * MASS_FACTOR, 6.371e6 * RADIUS_FACTOR, {1.5e11, 0, 0}, {0, 30000, 0}},
        // Mars
        {6.42e23 * MASS_FACTOR, 3.396e6 * RADIUS_FACTOR, {2.5e11, 0, 0}, {0, 24000, 0}},
        // Jupiter
        {1.899e27 * MASS_FACTOR, 7.149e7 * RADIUS_FACTOR, {8e11, 0, 0}, {0, 13000, 0}},
        // Saturn
        {5.688e26 * MASS_FACTOR, 6.027e7 * RADIUS_FACTOR, {1.5e12, 0, 0}, {0, 9000, 0}},
        // Uranus
        {8.683e25 * MASS_FACTOR, 2.556e7 * RADIUS_FACTOR, {3e12, 0, 0}, {0, 6800, 0}},
        // Neptune
        {1.024e26 * MASS_FACTOR, 2.477e7 * RADIUS_FACTOR, {4.5e12, 0, 0}, {0, 5400, 0}}
    };

    // Number of planets
    int n_planets = sizeof(planets) / sizeof(Planet);

    // Time step (s)
    double dt = 3600;

    // Total simulation time (s)
    double simulation_time = 31557600;  // 1 year

    // Main simulation loop
    for (double t = 0; t < simulation_time; t += dt) {
        // Calculate the gravitational force between each pair of planets
        for (int i = 0; i < n_planets; i++) {
            for (int j = i + 1; j < n_planets; j++) {
                // Calculate the distance between the two planets
                double dx = planets[i].position[0] - planets[j].position[0];
                double dy = planets[i].position[1] - planets[j].position[1];
                double dz = planets[i].position[2] - planets[j].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                // Calculate the gravitational force between the two planets
                double force = G * planets[i].mass * planets[j].mass / (distance * distance);

                // Calculate the direction of the gravitational force
                double force_x = force * dx / distance;
                double force_y = force * dy / distance;
                double force_z = force * dz / distance;

                // Update the acceleration of the two planets
                planets[i].velocity[0] += dt * force_x / planets[i].mass;
                planets[i].velocity[1] += dt * force_y / planets[i].mass;
                planets[i].velocity[2] += dt * force_z / planets[i].mass;
                planets[j].velocity[0] -= dt * force_x / planets[j].mass;
                planets[j].velocity[1] -= dt * force_y / planets[j].mass;
                planets[j].velocity[2] -= dt * force_z / planets[j].mass;
            }
        }

        // Update the positions of the planets and time
        for (int i = 0; i < n_planets; i++) {
            planets[i].position[0] += dt * planets[i].velocity[0];
            planets[i].position[1] += dt * planets[i].velocity[1];
            planets[i].position[2] += dt * planets[i].velocity[2];
        }
    }

    // Output the final positions of the planets
    for (int i = 0; i < n_planets; i++) {
        printf("Planet %d:\n", i + 1);
        printf("  Position: (%f, %f, %f) m\n", planets[i].position[0], planets[i].position[1], planets[i].position[2]);
        printf("  Velocity: (%f, %f, %f) m/s\n", planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }

    return 0;
}