//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265358979323846
#define MAX_BODIES 10

typedef struct {
    char name[30];
    double mass;    // in kg
    double x;       // position x in meters
    double y;       // position y in meters
    double vx;      // velocity x in m/s
    double vy;      // velocity y in m/s
} CelestialBody;

void initializeBody(CelestialBody *body, const char *name, double mass, double x, double y, double vx, double vy) {
    strcpy(body->name, name);
    body->mass = mass;
    body->x = x;
    body->y = y;
    body->vx = vx;
    body->vy = vy;
}

void printBody(const CelestialBody *body) {
    printf("Name: %s, Mass: %.2e kg, Position: (%.2f, %.2f) m, Velocity: (%.2f, %.2f) m/s\n",
           body->name, body->mass, body->x, body->y, body->vx, body->vy);
}

double calculateForce(const CelestialBody *a, const CelestialBody *b) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double distance = sqrt(dx * dx + dy * dy);
    return (G * a->mass * b->mass) / (distance * distance);
}

void updateVelocities(CelestialBody *bodies, int numBodies, double dt) {
    for (int i = 0; i < numBodies; i++) {
        double ax = 0.0, ay = 0.0; // Acceleration components

        for (int j = 0; j < numBodies; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = calculateForce(&bodies[i], &bodies[j]);
                
                ax += force * dx / (bodies[i].mass * distance);
                ay += force * dy / (bodies[i].mass * distance);
            }
        }

        // Update velocities based on acceleration
        bodies[i].vx += ax * dt;
        bodies[i].vy += ay * dt;
    }
}

void updatePositions(CelestialBody *bodies, int numBodies, double dt) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }
}

void simulateGravitationalInteraction(CelestialBody *bodies, int numBodies, double timeSteps, double dt) {
    for (double t = 0; t < timeSteps; t += dt) {
        updateVelocities(bodies, numBodies, dt);
        updatePositions(bodies, numBodies, dt);
    }
}

int main() {
    CelestialBody bodies[MAX_BODIES];
    int numBodies = 0;

    // Example bodies initialization
    initializeBody(&bodies[numBodies++], "Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0);
    initializeBody(&bodies[numBodies++], "Moon", 7.348e22, 384400000.0, 0.0, 0.0, 1022.0); // Approx orbit velocity

    // Simulation parameters
    double timeSteps = 60 * 60 * 24; // One day in seconds
    double dt = 60;                   // Time step of 1 minute

    printf("Starting simulation of gravitational interactions:\n");
    for (int step = 0; step < 5; step++) {
        simulateGravitationalInteraction(bodies, numBodies, timeSteps, dt);
        printf("After %.1f Days:\n", (step + 1) * (timeSteps / (60 * 60 * 24)));
        for (int i = 0; i < numBodies; i++) {
            printBody(&bodies[i]);
        }
        printf("\n");
    }

    return 0;
}