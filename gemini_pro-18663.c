//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: sophisticated
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.673e-11  // Gravitational constant (N m^2 kg^-2)
#define DAY 24.0 * 60.0 * 60.0 // Seconds in a day
#define YEAR 365.25 * DAY       // Seconds in a year

typedef struct {
    double mass;     // Mass (kg)
    double x;        // x-coordinate (m)
    double y;        // y-coordinate (m)
    double z;        // z-coordinate (m)
    double vx;       // x-velocity (m/s)
    double vy;       // y-velocity (m/s)
    double vz;       // z-velocity (m/s)
} Planet;

void update_velocities(Planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * planets[i].mass * planets[j].mass / (r * r);
            planets[i].vx += force * dx / r * dt;
            planets[i].vy += force * dy / r * dt;
            planets[i].vz += force * dz / r * dt;
            planets[j].vx -= force * dx / r * dt;
            planets[j].vy -= force * dy / r * dt;
            planets[j].vz -= force * dz / r * dt;
        }
    }
}

void update_positions(Planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

int main() {
    // Create the planets
    Planet planets[] = {
        {1.989e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0}, // Sun
        {5.972e24, 0.0, 1.5e11, 0.0, 0.0, 30000.0, 0.0}, // Earth
        {0.642e24, 0.0, 2.28e11, 0.0, 0.0, 12000.0, 0.0}, // Venus
        {1899e24, 0.0, -2.4e11, 0.0, 0.0, -9000.0, 0.0}, // Mars
        {568e24, 0.0, -7.78e11, 0.0, 0.0, -6000.0, 0.0}, // Jupiter
        {86e24, 0.0, -1.43e12, 0.0, 0.0, -5000.0, 0.0}, // Saturn
        {102e24, 0.0, -2.87e12, 0.0, 0.0, -4000.0, 0.0}, // Uranus
        {14e24, 0.0, -4.5e12, 0.0, 0.0, -3000.0, 0.0} // Neptune
    };

    int num_planets = sizeof(planets) / sizeof(planets[0]);

    // Set the initial time
    double t = 0.0;

    // Set the time step
    double dt = 3600.0; // 1 hour

    // Run the simulation for 100 years
    for (int i = 0; i < 100 * 365.25; i++) {
        // Update the velocities
        update_velocities(planets, num_planets, dt);

        // Update the positions
        update_positions(planets, num_planets, dt);

        // Print the positions of the planets
        for (int j = 0; j < num_planets; j++) {
            printf("%f %f %f\n", planets[j].x, planets[j].y, planets[j].z);
        }

        // Update the time
        t += dt;
    }

    return 0;
}