//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Define the planet structure
typedef struct {
    double x, y, z; // Position in 3D space
    double vx, vy, vz; // Velocity in 3D space
    double m; // Mass of the planet
} Planet;

// Define the simulation parameters
#define N_PLANETS 10 // Number of planets in the simulation
#define TIME_STEP 0.001 // Time step for the simulation
#define SIMULATION_TIME 1000 // Total simulation time in seconds

// Function to calculate the gravitational force between two planets
void calculate_forces(Planet planets[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx*dx + dy*dy + dz*dz);
            double f = G * planets[i].m * planets[j].m / (r*r*r);
            planets[i].vx -= f*dx/r;
            planets[i].vy -= f*dy/r;
            planets[i].vz -= f*dz/r;
        }
    }
}

// Function to update the position and velocity of the planets
void update_planets(Planet planets[], int n, double dt) {
    for (int i = 0; i < n; i++) {
        planets[i].x += planets[i].vx*dt;
        planets[i].y += planets[i].vy*dt;
        planets[i].z += planets[i].vz*dt;
    }
}

int main() {
    // Initialize the planets
    Planet planets[N_PLANETS];
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].z = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;
    planets[0].vz = 0;
    planets[0].m = 1; // Sun

    for (int i = 1; i < N_PLANETS; i++) {
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;
        planets[i].vx = rand() % 100 - 50;
        planets[i].vy = rand() % 100 - 50;
        planets[i].vz = rand() % 100 - 50;
        planets[i].m = rand() % 100 + 1; // Random mass between 1 and 100
    }

    // Run the simulation
    for (double t = 0; t < SIMULATION_TIME; t += TIME_STEP) {
        calculate_forces(planets, N_PLANETS);
        update_planets(planets, N_PLANETS, TIME_STEP);
    }

    // Print the final positions of the planets
    printf("Final positions of the planets:\n");
    for (int i = 0; i < N_PLANETS; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i+1, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}