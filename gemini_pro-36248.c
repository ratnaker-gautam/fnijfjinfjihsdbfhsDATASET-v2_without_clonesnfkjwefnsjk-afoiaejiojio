//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 kg^-2)

typedef struct {
    double m; // Mass (kg)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double z; // Z-coordinate (m)
    double vx; // X-component of velocity (m/s)
    double vy; // Y-component of velocity (m/s)
    double vz; // Z-component of velocity (m/s)
} Planet;

int main(int argc, char *argv[]) {
    // Check for valid number of arguments
    if (argc != 5) {
        printf("Usage: %s <mass> <x> <y> <z>\n", argv[0]);
        return 1;
    }

    // Parse arguments
    double m = atof(argv[1]);
    double x = atof(argv[2]);
    double y = atof(argv[3]);
    double z = atof(argv[4]);

    // Create a new planet
    Planet planet = {m, x, y, z, 0, 0, 0};

    // Simulation parameters
    double dt = 1; // Time step (s)
    double t = 0; // Time (s)
    double t_end = 1000; // End time (s)

    // Main simulation loop
    while (t < t_end) {
        // Calculate gravitational force on the planet
        double fx = 0, fy = 0, fz = 0;
        for (int i = 0; i < argc - 1; i++) {
            // Calculate the distance between the planet and the other particle
            double dx = x - atof(argv[i + 2]);
            double dy = y - atof(argv[i + 3]);
            double dz = z - atof(argv[i + 4]);
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the gravitational force
            fx += -G * m * atof(argv[i + 1]) * dx / (r * r * r);
            fy += -G * m * atof(argv[i + 1]) * dy / (r * r * r);
            fz += -G * m * atof(argv[i + 1]) * dz / (r * r * r);
        }

        // Update the planet's velocity and position
        planet.vx += fx * dt;
        planet.vy += fy * dt;
        planet.vz += fz * dt;
        planet.x += planet.vx * dt;
        planet.y += planet.vy * dt;
        planet.z += planet.vz * dt;

        // Update time
        t += dt;
    }

    // Print the planet's final position and velocity
    printf("Final position: (%f, %f, %f) m\n", planet.x, planet.y, planet.z);
    printf("Final velocity: (%f, %f, %f) m/s\n", planet.vx, planet.vy, planet.vz);

    return 0;
}