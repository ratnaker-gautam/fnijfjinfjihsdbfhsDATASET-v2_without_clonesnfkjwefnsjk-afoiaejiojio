//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define AU 1.496e11 // Astronomical unit
#define YEAR 31557600 // Seconds in a year

typedef struct {
    double mass; // Mass of the planet in Earth masses
    double x; // x-coordinate of the planet in AU
    double y; // y-coordinate of the planet in AU
    double z; // z-coordinate of the planet in AU
    double vx; // x-component of the planet's velocity in AU/year
    double vy; // y-component of the planet's velocity in AU/year
    double vz; // z-component of the planet's velocity in AU/year
} Planet;

// Initialize the planets
Planet planets[] = {
    {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0}, // Sun
    {0.000003003, 0.3871, 0.0, 0.0, 0.0, 29.78, 0.0}, // Mercury
    {0.00005972, 0.7233, 0.0, 0.0, 0.0, 24.13, 0.0}, // Venus
    {0.000003229, 1.0000, 0.0, 0.0, 0.0, 30.00, 0.0}, // Earth
    {0.000000064, 1.5237, 0.0, 0.0, 0.0, 19.04, 0.0}, // Mars
    {0.00002858, 5.2044, 0.0, 0.0, 0.0, 13.06, 0.0}, // Jupiter
    {0.00000954, 9.5471, 0.0, 0.0, 0.0, 9.69, 0.0}, // Saturn
    {0.00000247, 19.2184, 0.0, 0.0, 0.0, 6.81, 0.0}, // Uranus
    {0.00000135, 30.1103, 0.0, 0.0, 0.0, 5.43, 0.0}  // Neptune
};

// Calculate the gravitational force between two planets
void calculate_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1->mass * p2->mass / (r*r);
    p1->vx += f * dx / r;
    p1->vy += f * dy / r;
    p1->vz += f * dz / r;
    p2->vx -= f * dx / r;
    p2->vy -= f * dy / r;
    p2->vz -= f * dz / r;
}

// Update the velocities and positions of the planets
void update_planets() {
    for (int i = 0; i < 9; i++) {
        for (int j = i+1; j < 9; j++) {
            calculate_force(&planets[i], &planets[j]);
        }
        planets[i].x += planets[i].vx * YEAR / AU;
        planets[i].y += planets[i].vy * YEAR / AU;
        planets[i].z += planets[i].vz * YEAR / AU;
    }
}

// Print the positions of the planets
void print_planets() {
    for (int i = 1; i < 9; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
}

// Main function
int main() {
    for (int i = 0; i < 100000; i++) {
        update_planets();
        if (i % 1000 == 0) {
            print_planets();
        }
    }
    return 0;
}