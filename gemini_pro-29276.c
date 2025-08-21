//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the planet
#define MASS 100000.0

// Define the gravitational constant
#define G 6.674e-11

// Define the time step
#define DT 0.01

// Define the number of planets
#define N 10

// Define the planet's position
typedef struct {
    double x;
    double y;
    double z;
} Position;

// Define the planet's velocity
typedef struct {
    double vx;
    double vy;
    double vz;
} Velocity;

// Define the planet's mass
typedef struct {
    double mass;
} Mass;

// Define the planet's structure
typedef struct {
    Position position;
    Velocity velocity;
    Mass mass;
} Planet;

// Initialize the planets
Planet planets[N];

// Initialize the forces
double forces[N][3];

// Main function
int main() {
    // Set the initial conditions
    for (int i = 0; i < N; i++) {
        planets[i].position.x = (double)rand() / (double)RAND_MAX;
        planets[i].position.y = (double)rand() / (double)RAND_MAX;
        planets[i].position.z = (double)rand() / (double)RAND_MAX;
        planets[i].velocity.vx = 0.0;
        planets[i].velocity.vy = 0.0;
        planets[i].velocity.vz = 0.0;
        planets[i].mass.mass = 1.0;
    }

    // Simulate the gravity
    for (int t = 0; t < 1000; t++) {
        // Calculate the forces
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (i != j) {
                    double dx = planets[i].position.x - planets[j].position.x;
                    double dy = planets[i].position.y - planets[j].position.y;
                    double dz = planets[i].position.z - planets[j].position.z;
                    double r = sqrt(dx * dx + dy * dy + dz * dz);
                    double f = G * planets[i].mass.mass * planets[j].mass.mass / (r * r);
                    forces[i][0] += f * dx / r;
                    forces[i][1] += f * dy / r;
                    forces[i][2] += f * dz / r;
                }
            }
        }

        // Update the velocities
        for (int i = 0; i < N; i++) {
            planets[i].velocity.vx += forces[i][0] * DT / planets[i].mass.mass;
            planets[i].velocity.vy += forces[i][1] * DT / planets[i].mass.mass;
            planets[i].velocity.vz += forces[i][2] * DT / planets[i].mass.mass;
        }

        // Update the positions
        for (int i = 0; i < N; i++) {
            planets[i].position.x += planets[i].velocity.vx * DT;
            planets[i].position.y += planets[i].velocity.vy * DT;
            planets[i].position.z += planets[i].velocity.vz * DT;
        }
    }

    // Print the final positions
    for (int i = 0; i < N; i++) {
        printf("Planet %d:\n", i);
        printf(" - Position: (%f, %f, %f)\n", planets[i].position.x, planets[i].position.y, planets[i].position.z);
        printf(" - Velocity: (%f, %f, %f)\n\n", planets[i].velocity.vx, planets[i].velocity.vy, planets[i].velocity.vz);
    }

    return 0;
}