//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define G 6.674e-11 // Gravitational constant in m^3 kg^-1 s^-2
#define MASS_SUN 1.989e30 // Mass of the Sun in kg
#define MASS_EARTH 5.972e24 // Mass of the Earth in kg
#define MASS_MOON 7.348e22 // Mass of the Moon in kg
#define DT 3600 // Timestep in seconds (1 hour)

// Structure to represent a planet
typedef struct {
    double mass; // Mass in kg
    double x, y, z; // Position in m
    double vx, vy, vz; // Velocity in m/s
} Planet;

// Array of planets
Planet planets[] = {
    {MASS_SUN, 0, 0, 0, 0, 0, 0}, // Sun
    {MASS_EARTH, 1e11, 0, 0, 0, 29780, 0}, // Earth
    {MASS_MOON, 3.844e8, 0, 0, 0, 0, 1022} // Moon
};

// Number of planets
int n_planets = sizeof(planets) / sizeof(Planet);

// Function to calculate the gravitational force between two planets
void calc_grav_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1->mass * p2->mass / (r*r);
    p1->vx += f * dx / r * DT;
    p1->vy += f * dy / r * DT;
    p1->vz += f * dz / r * DT;
    p2->vx -= f * dx / r * DT;
    p2->vy -= f * dy / r * DT;
    p2->vz -= f * dz / r * DT;
}

// Function to update the positions and velocities of all planets
void update_planets() {
    // Calculate the gravitational force between all pairs of planets
    for (int i = 0; i < n_planets; i++) {
        for (int j = i + 1; j < n_planets; j++) {
            calc_grav_force(&planets[i], &planets[j]);
        }
    }
    // Update the positions and velocities of all planets
    for (int i = 0; i < n_planets; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

// Function to print the positions and velocities of all planets
void print_planets() {
    printf("Positions and velocities of planets:\n");
    for (int i = 0; i < n_planets; i++) {
        printf("Planet %d:\n", i);
        printf("  Position: (%.2f, %.2f, %.2f) m\n", planets[i].x, planets[i].y, planets[i].z);
        printf("  Velocity: (%.2f, %.2f, %.2f) m/s\n", planets[i].vx, planets[i].vy, planets[i].vz);
    }
    printf("\n");
}

// Main function
int main() {
    // Print the initial positions and velocities of all planets
    print_planets();
    // Update the positions and velocities of all planets for 100 timesteps
    for (int i = 0; i < 100; i++) {
        update_planets();
    }
    // Print the final positions and velocities of all planets
    print_planets();
    return 0;
}