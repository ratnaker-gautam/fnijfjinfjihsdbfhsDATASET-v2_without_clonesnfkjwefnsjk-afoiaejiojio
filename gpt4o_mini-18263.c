//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // gravitational constant
#define PI 3.14159265
#define MAX_BODIES 100

typedef struct {
    double mass;             // mass of the body
    double position[3];     // position (x, y, z)
    double velocity[3];     // velocity (vx, vy, vz)
} CelestialBody;

void initializeBodies(CelestialBody bodies[], int count) {
    srand(time(0));
    for (int i = 0; i < count; i++) {
        bodies[i].mass = (rand() % 100 + 1) * 1e24; // Random mass between 1e24 and 1e26 kg
        for (int j = 0; j < 3; j++) {
            bodies[i].position[j] = (rand() % 2000 - 1000) * 1e3; // Random position between -1000 km and +1000 km
            bodies[i].velocity[j] = (rand() % 200 - 100) * 1e3; // Random velocity between -100 m/s and +100 m/s
        }
    }
}

void updatePosition(CelestialBody* body, double dt) {
    for (int i = 0; i < 3; i++) {
        body->position[i] += body->velocity[i] * dt;
    }
}

void calculateForces(CelestialBody bodies[], double forces[][3], int count) {
    for (int i = 0; i < count; i++) {
        // Reset forces for this body
        for (int j = 0; j < 3; j++) {
            forces[i][j] = 0;
        }
        
        for (int j = 0; j < count; j++) {
            if (i != j) {
                double dx = bodies[j].position[0] - bodies[i].position[0];
                double dy = bodies[j].position[1] - bodies[i].position[1];
                double dz = bodies[j].position[2] - bodies[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                
                if (distance > 0) {
                    double force = G * (bodies[i].mass * bodies[j].mass) / (distance * distance);
                    forces[i][0] += force * (dx / distance);
                    forces[i][1] += force * (dy / distance);
                    forces[i][2] += force * (dz / distance);
                }
            }
        }
    }
}

void updateVelocities(CelestialBody bodies[], double forces[][3], double dt, int count) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < 3; j++) {
            double acceleration = forces[i][j] / bodies[i].mass;
            bodies[i].velocity[j] += acceleration * dt;
        }
    }
}

void displayPositions(CelestialBody bodies[], int count) {
    printf("Positions of Celestial Bodies:\n");
    for (int i = 0; i < count; i++) {
        printf("Body %d: (%.2f, %.2f, %.2f) m\n", i, bodies[i].position[0], bodies[i].position[1], bodies[i].position[2]);
    }
    printf("\n");
}

int main() {
    CelestialBody bodies[MAX_BODIES];
    double forces[MAX_BODIES][3];
    int numBodies = 10; // You can change this value to simulate more or fewer bodies
    double timeStep = 10; // seconds
    double totalTime = 600; // seconds
    int steps = (int)(totalTime / timeStep);

    initializeBodies(bodies, numBodies);

    for (int step = 0; step < steps; step++) {
        calculateForces(bodies, forces, numBodies);
        updateVelocities(bodies, forces, timeStep, numBodies);
        for (int i = 0; i < numBodies; i++) {
            updatePosition(&bodies[i], timeStep);
        }
        if (step % 10 == 0) { // Display every 10 steps
            displayPositions(bodies, numBodies);
        }
    }

    return 0;
}