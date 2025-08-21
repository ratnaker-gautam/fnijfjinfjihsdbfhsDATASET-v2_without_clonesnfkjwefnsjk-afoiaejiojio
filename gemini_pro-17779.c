//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Simulation parameters
#define G 6.67e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define DT 10 // Time step (s)
#define N 10 // Number of planets

// Planet structure
typedef struct {
    double m; // Mass (kg)
    double r; // Radius (m)
    double x; // Position (m)
    double y; // Position (m)
    double vx; // Velocity (m/s)
    double vy; // Velocity (m/s)
} planet;

// Create a random planet
planet create_planet() {
    planet p;
    p.m = (double)rand() / (double)RAND_MAX * 1e24; // Random mass (1e24 kg)
    p.r = (double)rand() / (double)RAND_MAX * 1e6; // Random radius (1e6 m)
    p.x = (double)rand() / (double)RAND_MAX * 1e12; // Random position (1e12 m)
    p.y = (double)rand() / (double)RAND_MAX * 1e12; // Random position (1e12 m)
    p.vx = (double)rand() / (double)RAND_MAX * 1000; // Random velocity (1000 m/s)
    p.vy = (double)rand() / (double)RAND_MAX * 1000; // Random velocity (1000 m/s)
    return p;
}

// Update the positions and velocities of the planets
void update_planets(planet *planets, int n) {
    for (int i = 0; i < n; i++) {
        // Calculate the force on the planet from all other planets
        double fx = 0, fy = 0;
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double f = G * planets[i].m * planets[j].m / (r * r);
            fx += f * dx / r;
            fy += f * dy / r;
        }

        // Update the planet's position and velocity
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].vx += fx * DT / planets[i].m;
        planets[i].vy += fy * DT / planets[i].m;
    }
}

// Print the planets to the console
void print_planets(planet *planets, int n) {
    for (int i = 0; i < n; i++) {
        printf("Planet %d: (%.2e, %.2e)\n", i, planets[i].x, planets[i].y);
    }
}

int main() {
    // Create the planets
    planet planets[N];
    for (int i = 0; i < N; i++) {
        planets[i] = create_planet();
    }

    // Run the simulation
    for (int i = 0; i < 1000; i++) {
        update_planets(planets, N);
        print_planets(planets, N);
    }

    return 0;
}