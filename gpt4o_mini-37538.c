//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define G 6.67430e-11 // Universal gravitational constant

typedef struct {
    char name[20];
    double mass; // in kg
    double radius; // in meters
    double position[3]; // x, y, z coordinates
    double velocity[3]; // vx, vy, vz
} CelestialBody;

void initializeBody(CelestialBody *body, const char *name, double mass, double radius, 
                    double x, double y, double z, double vx, double vy, double vz) {
    snprintf(body->name, sizeof(body->name), "%s", name);
    body->mass = mass;
    body->radius = radius;
    body->position[0] = x;
    body->position[1] = y;
    body->position[2] = z;
    body->velocity[0] = vx;
    body->velocity[1] = vy;
    body->velocity[2] = vz;
}

void printBodyInfo(const CelestialBody *body) {
    printf("Celestial Body: %s\n", body->name);
    printf("Mass: %.2e kg\n", body->mass);
    printf("Radius: %.2f m\n", body->radius);
    printf("Position: (%.2f, %.2f, %.2f)\n", body->position[0], body->position[1], body->position[2]);
    printf("Velocity: (%.2f, %.2f, %.2f)\n", body->velocity[0], body->velocity[1], body->velocity[2]);
}

double calculateDistance(const CelestialBody *a, const CelestialBody *b) {
    return sqrt(pow(b->position[0] - a->position[0], 2) +
                pow(b->position[1] - a->position[1], 2) +
                pow(b->position[2] - a->position[2], 2));
}

void updateVelocity(CelestialBody *body1, CelestialBody *body2, double timestep) {
    double distance = calculateDistance(body1, body2);
    if (distance < 1e-10) {
        return; // Avoid division by zero
    }

    double force = (G * body1->mass * body2->mass) / (distance * distance);
    double acceleration = force / body1->mass;

    // Calculate direction of the force
    double direction[3] = {
        (body2->position[0] - body1->position[0]) / distance,
        (body2->position[1] - body1->position[1]) / distance,
        (body2->position[2] - body1->position[2]) / distance
    };

    // Update velocity based on acceleration
    body1->velocity[0] += direction[0] * acceleration * timestep;
    body1->velocity[1] += direction[1] * acceleration * timestep;
    body1->velocity[2] += direction[2] * acceleration * timestep;
}

void updatePosition(CelestialBody *body, double timestep) {
    body->position[0] += body->velocity[0] * timestep;
    body->position[1] += body->velocity[1] * timestep;
    body->position[2] += body->velocity[2] * timestep;
}

void simulate(CelestialBody bodies[], int numBodies, double timestep, int steps) {
    for (int step = 0; step < steps; ++step) {
        for (int i = 0; i < numBodies; ++i) {
            for (int j = i + 1; j < numBodies; ++j) {
                updateVelocity(&bodies[i], &bodies[j], timestep);
            }
        }
        
        for (int i = 0; i < numBodies; ++i) {
            updatePosition(&bodies[i], timestep);
            printBodyInfo(&bodies[i]);
            printf("\n");
        }
        printf("==================================================\n");
    }
}

int main() {
    CelestialBody bodies[2];
    initializeBody(&bodies[0], "Earth", 5.972e24, 6.371e6, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    initializeBody(&bodies[1], "Moon", 7.348e22, 1.7374e6, 384400e3, 0.0, 0.0, 0.0, 1022.0, 0.0);

    double timestep = 3600; // 1 hour in seconds
    int steps = 10; // Number of simulation steps

    simulate(bodies, 2, timestep, steps);

    return 0;
}