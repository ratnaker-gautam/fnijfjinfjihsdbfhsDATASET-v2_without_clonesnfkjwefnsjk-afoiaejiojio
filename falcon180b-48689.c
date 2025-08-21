//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67e-11 // Gravitational constant
#define DAY 86400 // Time for one day in seconds

// Structure for a planet
typedef struct {
    double mass; // Mass of the planet
    double x, y, z; // Position in 3D space
    double vx, vy, vz; // Velocity in 3D space
} Planet;

// Function to calculate the force between two planets
void force(Planet p1, Planet p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double dz = p2.z - p1.z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1.mass * p2.mass / (r*r);
    p1.vx -= dx * f / r;
    p1.vy -= dy * f / r;
    p1.vz -= dz * f / r;
    p2.vx += dx * f / r;
    p2.vy += dy * f / r;
    p2.vz += dz * f / r;
}

// Function to update the position and velocity of a planet
void update(Planet p, double dt) {
    p.x += p.vx * dt;
    p.y += p.vy * dt;
    p.z += p.vz * dt;
}

// Function to print the current state of the solar system
void print(Planet sun, Planet earth, double time) {
    printf("%.2f days have passed.\n", time / DAY);
    printf("Sun's position: (%.2f, %.2f, %.2f)\n", sun.x, sun.y, sun.z);
    printf("Earth's position: (%.2f, %.2f, %.2f)\n", earth.x, earth.y, earth.z);
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator

    // Initialize the sun and earth
    Planet sun = {1.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    Planet earth = {5.97e-6, 1.0, 0.0, 0.0, 0.0, 0.0};

    // Simulate the solar system for 365 days
    for (int i = 0; i < 365; i++) {
        // Calculate the force between the sun and earth
        force(sun, earth);

        // Update the position and velocity of the earth
        update(earth, 86400);

        // Print the current state of the solar system
        print(sun, earth, i);
    }

    return 0;
}