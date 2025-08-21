//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time step for simulation
#define NUM_BODIES 2 // Number of celestial bodies

typedef struct {
    char name[30];
    double mass; // in kg
    double x;    // Position x-coordinate
    double y;    // Position y-coordinate
    double vx;   // Velocity in x-direction
    double vy;   // Velocity in y-direction
} Body;

void initializeBodies(Body bodies[]);
void computeGravitationalForces(Body bodies[], double fx[], double fy[]);
void updatePositions(Body bodies[], double fx[], double fy[]);
void printState(const Body bodies[]);

int main() {
    Body bodies[NUM_BODIES];
    initializeBodies(bodies);

    printf("A celestial dance begins under the watchful eye of the cosmos!\n");

    for (double t = 0; t < 10; t += TIME_STEP) {
        double fx[NUM_BODIES] = {0};
        double fy[NUM_BODIES] = {0};

        computeGravitationalForces(bodies, fx, fy);
        updatePositions(bodies, fx, fy);
        printState(bodies);

        // For the sake of romance, let's pause a moment to feel the universe
        printf("The universe whispers: Time = %.2f seconds\n", t);
        usleep(200000); // Simulate a romantic pause of 0.2 seconds
    }

    printf("Their love journey in the cosmos has been beautiful...\n");
    return 0;
}

void initializeBodies(Body bodies[]) {
    // Initialize two romantic celestial bodies
    strcpy(bodies[0].name, "Lover A");
    bodies[0].mass = 5.972e24; // Mass of Earth
    bodies[0].x = -1e11; // Starting position
    bodies[0].y = 0;
    bodies[0].vx = 0; // Starting velocity
    bodies[0].vy = 30e3; // Orbital speed in m/s

    strcpy(bodies[1].name, "Lover B");
    bodies[1].mass = 7.347673e22; // Mass of Moon
    bodies[1].x = 1e11; // Starting position
    bodies[1].y = 0;
    bodies[1].vx = 0;
    bodies[1].vy = 10e3; // A slightly slower speed
}

void computeGravitationalForces(Body bodies[], double fx[], double fy[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = i + 1; j < NUM_BODIES; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double distance = sqrt(dx * dx + dy * dy);
            double force = G * bodies[i].mass * bodies[j].mass / (distance * distance);

            fx[i] += force * (dx / distance);
            fx[j] -= force * (dx / distance);
            fy[i] += force * (dy / distance);
            fy[j] -= force * (dy / distance);
        }
    }
}

void updatePositions(Body bodies[], double fx[], double fy[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vx += fx[i] / bodies[i].mass * TIME_STEP;
        bodies[i].vy += fy[i] / bodies[i].mass * TIME_STEP;
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

void printState(const Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("%s:\n", bodies[i].name);
        printf("  Position: (%.2e, %.2e)\n", bodies[i].x, bodies[i].y);
        printf("  Velocity: (%.2f, %.2f)\n", bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}