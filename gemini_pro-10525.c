//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the masses of the planets (in Earth masses)
#define M_SUN 1.0
#define M_MERCURY 0.055
#define M_VENUS 0.815
#define M_EARTH 1.0
#define M_MARS 0.107
#define M_JUPITER 317.8
#define M_SATURN 95.2
#define M_URANUS 14.5
#define M_NEPTUNE 17.1

// Define the gravitational constant (in AU^3 / (Earth mass * day^2))
#define G 0.0002959122082855911

// Define the time step (in days)
#define DT 0.001

// Define the number of planets
#define N_PLANETS 9

// Define the structure of a planet
typedef struct {
    double mass;  // Mass (in Earth masses)
    double x;     // X-coordinate (in AU)
    double y;     // Y-coordinate (in AU)
    double z;     // Z-coordinate (in AU)
    double vx;    // X-velocity (in AU/day)
    double vy;    // Y-velocity (in AU/day)
    double vz;    // Z-velocity (in AU/day)
} Planet;

// Define the array of planets
Planet planets[N_PLANETS] = {
    {M_SUN, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {M_MERCURY, 0.387, 0.0, 0.0, 0.0, 12.44, 0.0},
    {M_VENUS, 0.723, 0.0, 0.0, 0.0, 7.28, 0.0},
    {M_EARTH, 1.0, 0.0, 0.0, 0.0, 3.0, 0.0},
    {M_MARS, 1.524, 0.0, 0.0, 0.0, 1.88, 0.0},
    {M_JUPITER, 5.2, 0.0, 0.0, 0.0, 0.47, 0.0},
    {M_SATURN, 9.54, 0.0, 0.0, 0.0, 0.32, 0.0},
    {M_URANUS, 19.22, 0.0, 0.0, 0.0, 0.22, 0.0},
    {M_NEPTUNE, 30.11, 0.0, 0.0, 0.0, 0.18, 0.0}
};

// Calculate the force on a planet due to another planet
void calculate_force(Planet *planet1, Planet *planet2, double *fx, double *fy, double *fz) {
    double dx = planet2->x - planet1->x;
    double dy = planet2->y - planet1->y;
    double dz = planet2->z - planet1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * planet1->mass * planet2->mass / (r * r * r);
    *fx += f * dx / r;
    *fy += f * dy / r;
    *fz += f * dz / r;
}

// Update the velocity and position of a planet
void update_planet(Planet *planet) {
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    
    // Calculate the force on the planet due to all other planets
    for (int i = 0; i < N_PLANETS; i++) {
        if (planet != &planets[i]) {
            calculate_force(planet, &planets[i], &fx, &fy, &fz);
        }
    }
    
    // Update the velocity of the planet
    planet->vx += DT * fx / planet->mass;
    planet->vy += DT * fy / planet->mass;
    planet->vz += DT * fz / planet->mass;
    
    // Update the position of the planet
    planet->x += DT * planet->vx;
    planet->y += DT * planet->vy;
    planet->z += DT * planet->vz;
}

// Main function
int main() {
    // Print the initial positions and velocities of the planets
    printf("Initial positions and velocities of the planets:\n");
    for (int i = 0; i < N_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f), (%.2f, %.2f, %.2f)\n", i+1, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }
    
    // Update the positions and velocities of the planets for a specified number of time steps
    for (int i = 0; i < 100000; i++) {
        for (int j = 0; j < N_PLANETS; j++) {
            update_planet(&planets[j]);
        }
    }
    
    // Print the final positions and velocities of the planets
    printf("\nFinal positions and velocities of the planets:\n");
    for (int i = 0; i < N_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f), (%.2f, %.2f, %.2f)\n", i+1, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }
    
    return 0;
}