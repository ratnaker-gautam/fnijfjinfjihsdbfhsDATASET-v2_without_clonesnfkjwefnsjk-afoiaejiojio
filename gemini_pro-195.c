//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.674e-11 // gravitational constant
#define DT 1 // time step (seconds)
#define NUM_PLANETS 10 // number of planets

typedef struct {
    double mass; // mass (kg)
    double x; // x-coordinate (m)
    double y; // y-coordinate (m)
    double z; // z-coordinate (m)
    double vx; // x-velocity (m/s)
    double vy; // y-velocity (m/s)
    double vz; // z-velocity (m/s)
} Planet;

Planet planets[NUM_PLANETS];

void initializePlanets() {
    // Initialize planets with random masses, positions, and velocities.
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = (double)rand() / RAND_MAX * 1e24; // random mass between 1e24 and 1e25 kg
        planets[i].x = (double)rand() / RAND_MAX * 1e12; // random x-coordinate between -1e12 and 1e12 m
        planets[i].y = (double)rand() / RAND_MAX * 1e12; // random y-coordinate between -1e12 and 1e12 m
        planets[i].z = (double)rand() / RAND_MAX * 1e12; // random z-coordinate between -1e12 and 1e12 m
        planets[i].vx = (double)rand() / RAND_MAX * 1000; // random x-velocity between -1000 and 1000 m/s
        planets[i].vy = (double)rand() / RAND_MAX * 1000; // random y-velocity between -1000 and 1000 m/s
        planets[i].vz = (double)rand() / RAND_MAX * 1000; // random z-velocity between -1000 and 1000 m/s
    }
}

void updatePositions() {
    // Update the positions of the planets based on their velocities and time step.
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

void calculateForces() {
    // Calculate the gravitational forces between all pairs of planets.
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            // Calculate the distance between the two planets.
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double dz = planets[i].z - planets[j].z;
            double distance = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the gravitational force between the two planets.
            double force = G * planets[i].mass * planets[j].mass / (distance * distance);

            // Calculate the unit vector pointing from planet i to planet j.
            double unit_vector_x = dx / distance;
            double unit_vector_y = dy / distance;
            double unit_vector_z = dz / distance;

            // Calculate the force vector acting on planet i due to planet j.
            double force_vector_x = force * unit_vector_x;
            double force_vector_y = force * unit_vector_y;
            double force_vector_z = force * unit_vector_z;

            // Add the force vector to the acceleration of planet i.
            planets[i].vx += force_vector_x / planets[i].mass * DT;
            planets[i].vy += force_vector_y / planets[i].mass * DT;
            planets[i].vz += force_vector_z / planets[i].mass * DT;

            // Add the negative force vector to the acceleration of planet j.
            planets[j].vx -= force_vector_x / planets[j].mass * DT;
            planets[j].vy -= force_vector_y / planets[j].mass * DT;
            planets[j].vz -= force_vector_z / planets[j].mass * DT;
        }
    }
}

int main() {
    // Initialize the planets.
    initializePlanets();

    // Run the simulation for a specified number of time steps.
    for (int i = 0; i < 10000; i++) {
        // Update the positions of the planets.
        updatePositions();

        // Calculate the forces between the planets.
        calculateForces();
    }

    // Print the final positions of the planets.
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}