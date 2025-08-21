//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M 5.972e24

// Define the radius of the Earth in meters
#define R 6.371e6

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double m;
    Vector r;
} Planet;

// Function to calculate the distance between two points
double distance(Vector a, Vector b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2) + pow(a.z - b.z, 2));
}

// Function to calculate the force between two planets
Vector force(Planet a, Planet b) {
    Vector f;
    double r = distance(a.r, b.r);
    f.x = G * a.m * b.m * (a.r.x - b.r.x) / pow(r, 3);
    f.y = G * a.m * b.m * (a.r.y - b.r.y) / pow(r, 3);
    f.z = G * a.m * b.m * (a.r.z - b.r.z) / pow(r, 3);
    return f;
}

// Function to update the position of a planet
void update(Planet *p, Vector f, double dt) {
    p->r.x += f.x * dt / p->m;
    p->r.y += f.y * dt / p->m;
    p->r.z += f.z * dt / p->m;
}

// Main function
int main() {
    // Define the planets
    Planet planets[] = {
        {M, {0, 0, 0}},
        {1.989e30, {-1.5e11, 0, 0}},
        {5.684e26, {-4e11, 0, 0}},
        {86.3e24, {2e11, 0, 0}},
        {18.98e24, {4e11, 0, 0}}
    };

    // Define the time step
    double dt = 3600;

    // Simulate the planets for 100 years
    for (int i = 0; i < 100 * 365 * 24; i++) {
        // Calculate the forces between the planets
        for (int j = 0; j < 5; j++) {
            for (int k = j + 1; k < 5; k++) {
                Vector f = force(planets[j], planets[k]);
                update(&planets[j], f, dt);
                update(&planets[k], f, dt);
            }
        }

        // Print the positions of the planets
        for (int j = 0; j < 5; j++) {
            printf("%f %f %f\n", planets[j].r.x, planets[j].r.y, planets[j].r.z);
        }
    }

    return 0;
}