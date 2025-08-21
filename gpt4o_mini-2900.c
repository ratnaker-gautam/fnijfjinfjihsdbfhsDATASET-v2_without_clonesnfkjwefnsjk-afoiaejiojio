//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

#define GRAVITATIONAL_CONSTANT 6.67430e-11
#define TIME_INTERVAL 0.01
#define MAX_BODIES 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double mass;  // in kg
    double position[3];  // x, y, z coordinates
    double velocity[3];  // velocity in x, y, z
} CelestialBody;

CelestialBody bodies[MAX_BODIES];
int bodyCount = 0;

void addCelestialBody(const char *name, double mass, double x, double y, double z, double vx, double vy, double vz) {
    if (bodyCount < MAX_BODIES) {
        strncpy(bodies[bodyCount].name, name, MAX_NAME_LENGTH);
        bodies[bodyCount].mass = mass;
        bodies[bodyCount].position[0] = x;
        bodies[bodyCount].position[1] = y;
        bodies[bodyCount].position[2] = z;
        bodies[bodyCount].velocity[0] = vx;
        bodies[bodyCount].velocity[1] = vy;
        bodies[bodyCount].velocity[2] = vz;
        bodyCount++;
    } else {
        printf("Max body limit reached!\n");
    }
}

void calculateGravitationalForces() {
    double forces[MAX_BODIES][3] = {0};

    for (int i = 0; i < bodyCount; i++) {
        for (int j = 0; j < bodyCount; j++) {
            if (i == j) continue;

            double dx = bodies[j].position[0] - bodies[i].position[0];
            double dy = bodies[j].position[1] - bodies[i].position[1];
            double dz = bodies[j].position[2] - bodies[i].position[2];
            double distanceSquared = dx * dx + dy * dy + dz * dz;
            double forceMagnitude = (GRAVITATIONAL_CONSTANT * bodies[i].mass * bodies[j].mass) / distanceSquared;

            // Normalizing the direction of the force vector
            double distance = sqrt(distanceSquared);
            forces[i][0] += forceMagnitude * (dx / distance);
            forces[i][1] += forceMagnitude * (dy / distance);
            forces[i][2] += forceMagnitude * (dz / distance);
        }
    }

    for (int i = 0; i < bodyCount; i++) {
        for (int j = 0; j < 3; j++) {
            // Updating velocity based on force
            double acceleration = forces[i][j] / bodies[i].mass;
            bodies[i].velocity[j] += acceleration * TIME_INTERVAL;
        }
    }
}

void updatePositions() {
    for (int i = 0; i < bodyCount; i++) {
        for (int j = 0; j < 3; j++) {
            bodies[i].position[j] += bodies[i].velocity[j] * TIME_INTERVAL;
        }
    }
}

void printBodyStates() {
    for (int i = 0; i < bodyCount; i++) {
        printf("Celestial Body: %s\n", bodies[i].name);
        printf("Mass: %.2e kg\n", bodies[i].mass);
        printf("Position: (%.2f, %.2f, %.2f)\n", bodies[i].position[0], bodies[i].position[1], bodies[i].position[2]);
        printf("Velocity: (%.2f, %.2f, %.2f)\n\n", bodies[i].velocity[0], bodies[i].velocity[1], bodies[i].velocity[2]);
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));
    
    addCelestialBody("Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    addCelestialBody("Moon", 7.348e22, 384400000.0, 0.0, 0.0, 0.0, 1022.0, 0.0);
    addCelestialBody("Mars", 6.417e23, 227940000000.0, 0.0, 0.0, 0.0, 24000.0, 0.0);

    printf("Initial state of celestial bodies:\n\n");
    printBodyStates();

    double simulationTime = 0;
    double totalTime = 60 * 60 * 24; // A day in seconds

    while (simulationTime < totalTime) {
        calculateGravitationalForces();
        updatePositions();
        simulationTime += TIME_INTERVAL;

        if ((int)(simulationTime / TIME_INTERVAL) % 100 == 0) {
            printf("Time: %.2f seconds\n", simulationTime);
            printBodyStates();
            printf("---------------------------------------------------\n");
        }
    }

    printf("Final state of celestial bodies:\n\n");
    printBodyStates();

    return 0;
}