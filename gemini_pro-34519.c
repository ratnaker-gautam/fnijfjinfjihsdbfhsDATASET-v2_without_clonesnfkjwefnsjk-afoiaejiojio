//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITATIONAL_CONSTANT 6.67408e-11
#define SOLAR_MASS 1.9891e30
#define EARTH_MASS 5.972e24
#define MOON_MASS 7.348e22
#define MARS_MASS 6.417e23
#define JUPITER_MASS 1.899e27
#define SATURN_MASS 5.685e26
#define URANUS_MASS 8.683e25
#define NEPTUNE_MASS 1.024e26

typedef struct {
    double mass;
    double position[3];
    double velocity[3];
} Body;

Body bodies[] = {
    {SOLAR_MASS, {0, 0, 0}, {0, 0, 0}},
    {EARTH_MASS, {1.5e11, 0, 0}, {0, 29783, 0}},
    {MOON_MASS, {1.5e11 + 3.844e8, 0, 0}, {0, 2025, 0}},
    {MARS_MASS, {2.4e11, 0, 0}, {0, 24077, 0}},
    {JUPITER_MASS, {7.78e11, 0, 0}, {0, 13070, 0}},
    {SATURN_MASS, {1.43e12, 0, 0}, {0, 9690, 0}},
    {URANUS_MASS, {2.87e12, 0, 0}, {0, 6810, 0}},
    {NEPTUNE_MASS, {4.5e12, 0, 0}, {0, 5430, 0}}
};

int main() {
    double dt = 3600;  // timestep in seconds
    double t = 0;     // current time

    // Main simulation loop
    while (t < 1e8) {
        // Calculate the gravitational force on each body
        for (int i = 0; i < 8; i++) {
            for (int j = i + 1; j < 8; j++) {
                double dx = bodies[i].position[0] - bodies[j].position[0];
                double dy = bodies[i].position[1] - bodies[j].position[1];
                double dz = bodies[i].position[2] - bodies[j].position[2];
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force = GRAVITATIONAL_CONSTANT * bodies[i].mass * bodies[j].mass / (r * r);
                bodies[i].velocity[0] += force * dx / r * dt;
                bodies[i].velocity[1] += force * dy / r * dt;
                bodies[i].velocity[2] += force * dz / r * dt;
            }
        }

        // Update the positions and velocities of the bodies
        for (int i = 0; i < 8; i++) {
            bodies[i].position[0] += bodies[i].velocity[0] * dt;
            bodies[i].position[1] += bodies[i].velocity[1] * dt;
            bodies[i].position[2] += bodies[i].velocity[2] * dt;
        }

        // Print the positions of the bodies
        if ((int)(t / 1000) % 100 == 0) {
            printf("Time: %f\n", t);
            for (int i = 0; i < 8; i++) {
                printf("Body %d: (%f, %f, %f)\n", i, bodies[i].position[0], bodies[i].position[1], bodies[i].position[2]);
            }
        }

        t += dt;
    }

    return 0;
}