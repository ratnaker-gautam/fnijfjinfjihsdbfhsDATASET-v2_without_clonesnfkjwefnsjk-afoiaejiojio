//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

void init_planet(Planet *p, double mass, double x, double y, double z, double vx, double vy, double vz) {
    p->mass = mass;
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = vx;
    p->vy = vy;
    p->vz = vz;
}

void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

void update_velocity(Planet *p, double dt, Planet *other_planets, int num_planets) {
    double G = 6.67408e-11;
    for (int i = 0; i < num_planets; i++) {
        if (p != &other_planets[i]) {
            double dx = other_planets[i].x - p->x;
            double dy = other_planets[i].y - p->y;
            double dz = other_planets[i].z - p->z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double a = G * other_planets[i].mass / (r * r);
            p->vx += a * dx / r * dt;
            p->vy += a * dy / r * dt;
            p->vz += a * dz / r * dt;
        }
    }
}

int main() {
    // Set up the planets
    const int num_planets = 8;
    Planet planets[num_planets];
    init_planet(&planets[0], 1.989e30, 0, 0, 0, 0, 0, 0); // Sun
    init_planet(&planets[1], 3.302e23, 0.387e12, 0, 0, 0, 30000, 0); // Mercury
    init_planet(&planets[2], 4.869e24, 0.723e12, 0, 0, 0, 24000, 0); // Venus
    init_planet(&planets[3], 5.972e24, 1.496e12, 0, 0, 0, 20000, 0); // Earth
    init_planet(&planets[4], 6.419e23, 2.281e12, 0, 0, 0, 15000, 0); // Mars
    init_planet(&planets[5], 1.899e27, 7.786e12, 0, 0, 0, 10000, 0); // Jupiter
    init_planet(&planets[6], 5.685e26, 1.434e12, 0, 0, 0, 9000, 0); // Saturn
    init_planet(&planets[7], 8.683e25, 2.875e12, 0, 0, 0, 7000, 0); // Uranus

    // Set up the simulation parameters
    double dt = 600; // Time step in seconds
    double t_max = 1e9; // Total simulation time in seconds

    // Run the simulation
    for (double t = 0; t < t_max; t += dt) {
        // Update the positions of the planets
        for (int i = 0; i < num_planets; i++) {
            update_position(&planets[i], dt);
        }

        // Calculate the gravitational forces between the planets
        for (int i = 0; i < num_planets; i++) {
            update_velocity(&planets[i], dt, planets, num_planets);
        }
    }

    // Print the final positions of the planets
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2e, %.2e, %.2e)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}