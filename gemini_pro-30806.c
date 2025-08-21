//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define dt 1.0 // Time step

typedef struct {
    double m; // Mass
    double x; // Position x
    double y; // Position y
    double z; // Position z
    double vx; // Velocity x
    double vy; // Velocity y
    double vz; // Velocity z
} Planet;

Planet planets[100]; // Array of planets
int num_planets; // Number of planets

void calculate_forces() {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double dz = planets[i].z - planets[j].z;
            double distance = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * planets[i].m * planets[j].m / (distance * distance);
            double fx = force * dx / distance;
            double fy = force * dy / distance;
            double fz = force * dz / distance;
            planets[i].vx -= fx / planets[i].m * dt;
            planets[i].vy -= fy / planets[i].m * dt;
            planets[i].vz -= fz / planets[i].m * dt;
            planets[j].vx += fx / planets[j].m * dt;
            planets[j].vy += fy / planets[j].m * dt;
            planets[j].vz += fz / planets[j].m * dt;
        }
    }
}

void update_positions() {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    // Set up the planets
    Planet sun = {1.0e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    Planet earth = {5.97e24, 1.5e11, 0.0, 0.0, 0.0, 30000.0, 0.0};
    Planet moon = {7.34e22, 3.84e8, 0.0, 0.0, 0.0, 0.0, 1000.0};
    planets[0] = sun;
    planets[1] = earth;
    planets[2] = moon;
    num_planets = 3;

    // Run the simulation
    for (int i = 0; i < 1000; i++) {
        calculate_forces();
        update_positions();
    }

    // Print the final positions of the planets
    print_planets();

    return 0;
}