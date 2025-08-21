//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11   // Gravitational constant
#define EARTH_MASS 5.972e24 // Earth's mass in kg
#define EARTH_RADIUS 6.371e6 // Earth's radius in meters
#define NUM_BODIES 100000 // Number of bodies in the simulation

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

Body bodies[NUM_BODIES];

void initializeBodies() {
    // Initialize the bodies randomly within a sphere of radius EARTH_RADIUS
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = (double)rand() / (double)RAND_MAX * EARTH_MASS;
        bodies[i].x = (double)rand() / (double)RAND_MAX * 2 * EARTH_RADIUS - EARTH_RADIUS;
        bodies[i].y = (double)rand() / (double)RAND_MAX * 2 * EARTH_RADIUS - EARTH_RADIUS;
        bodies[i].z = (double)rand() / (double)RAND_MAX * 2 * EARTH_RADIUS - EARTH_RADIUS;
        bodies[i].vx = (double)rand() / (double)RAND_MAX * 200 - 100;
        bodies[i].vy = (double)rand() / (double)RAND_MAX * 200 - 100;
        bodies[i].vz = (double)rand() / (double)RAND_MAX * 200 - 100;
    }
}

void calculateForces() {
    // Calculate the forces between all pairs of bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
        for (int j = i + 1; j < NUM_BODIES; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double distance = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * bodies[i].mass * bodies[j].mass / (distance * distance);
            bodies[i].vx += force * dx / distance;
            bodies[i].vy += force * dy / distance;
            bodies[i].vz += force * dz / distance;
            bodies[j].vx -= force * dx / distance;
            bodies[j].vy -= force * dy / distance;
            bodies[j].vz -= force * dz / distance;
        }
    }
}

void updateVelocities() {
    // Update the velocities of all bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vx += bodies[i].vx * 0.01;
        bodies[i].vy += bodies[i].vy * 0.01;
        bodies[i].vz += bodies[i].vz * 0.01;
    }
}

void updatePositions() {
    // Update the positions of all bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * 0.01;
        bodies[i].y += bodies[i].vy * 0.01;
        bodies[i].z += bodies[i].vz * 0.01;
    }
}

int main() {
    initializeBodies();

    // Run the simulation for 100000 time steps
    for (int i = 0; i < 100000; i++) {
        calculateForces();
        updateVelocities();
        updatePositions();
    }

    return 0;
}