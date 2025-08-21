//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
const double G = 6.67408e-11; // Gravitational constant
const double dt = 0.001; // Time step
const double eps = 1e-6; // Tolerance for collision detection

// Structure representing a planet
typedef struct {
    double x, y, z; // Position (m)
    double vx, vy, vz; // Velocity (m/s)
    double m; // Mass (kg)
    double r; // Radius (m)
} Planet;

// Function to calculate the gravitational force between two planets
void gravity(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1->m * p2->m / (r*r);
    p1->vx += f * dx / p1->m * dt;
    p1->vy += f * dy / p1->m * dt;
    p1->vz += f * dz / p1->m * dt;
    p2->vx -= f * dx / p2->m * dt;
    p2->vy -= f * dy / p2->m * dt;
    p2->vz -= f * dz / p2->m * dt;
}

// Function to detect collisions between two planets
int collision(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    return (r < p1->r + p2->r + eps);
}

// Function to update the positions and velocities of all planets
void update(Planet *planets, int n) {
    // Calculate gravitational forces
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            gravity(&planets[i], &planets[j]);
        }
    }

    // Update positions and velocities
    for (int i = 0; i < n; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

// Main function
int main() {
    // Initialize planets
    Planet planets[] = {
        {0, 0, 0, 0, 0, 0, 5.972e24, 6.371e6}, // Earth
        {0, 0, -4e8, 0, 2e3, 0, 7.348e22, 1.738e6}, // Moon
        {2e8, 0, 0, 0, -3e3, 0, 1.989e30, 6.957e8}, // Sun
    };
    
    int n = sizeof(planets) / sizeof(planets[0]); // Number of planets

    // Simulation loop
    for (int i = 0; i < 100000; i++) {
        // Update positions and velocities
        update(planets, n);

        // Check for collisions
        for (int j = 0; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                if (collision(&planets[j], &planets[k])) {
                    // Handle collision
                    printf("Collision between planets %d and %d\n", j, k);
                }
            }
        }
    }

    return 0;
}