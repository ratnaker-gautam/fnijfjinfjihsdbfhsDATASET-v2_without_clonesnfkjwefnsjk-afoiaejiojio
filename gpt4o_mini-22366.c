//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: inquisitive
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 0.1 // time step for the simulation
#define MAX_BODIES 100 // maximum number of celestial bodies

typedef struct {
    char name[30];
    double mass; // in kg
    double position[3]; // x, y, z coordinates
    double velocity[3]; // velocity in x, y, z directions
} CelestialBody;

void calculateGravitationalForce(CelestialBody *body1, CelestialBody *body2, double force[3]) {
    double r[3], distance, distanceCube;

    for (int i = 0; i < 3; i++) {
        r[i] = body2->position[i] - body1->position[i];
    }

    distance = sqrt(pow(r[0], 2) + pow(r[1], 2) + pow(r[2], 2));
    distanceCube = pow(distance, 3);

    if (distance != 0) {
        for (int i = 0; i < 3; i++) {
            force[i] = (G * body1->mass * body2->mass * r[i]) / distanceCube;
        }
    } else {
        for (int i = 0; i < 3; i++) {
            force[i] = 0.0;
        }
    }
}

void updatePosition(CelestialBody *body, double time) {
    for (int i = 0; i < 3; i++) {
        body->position[i] += body->velocity[i] * time;
    }
}

void updateVelocity(CelestialBody *body, double force[3]) {
    double acceleration[3];

    for (int i = 0; i < 3; i++) {
        acceleration[i] = force[i] / body->mass;
        body->velocity[i] += acceleration[i] * TIME_STEP;
    }
}

void printState(CelestialBody bodies[], int bodyCount) {
    printf("Current State of Celestial Bodies:\n");
    for (int i = 0; i < bodyCount; i++) {
        printf("Name: %s, Mass: %.2e kg, Position: (%.2f, %.2f, %.2f), Velocity: (%.2f, %.2f, %.2f)\n",
            bodies[i].name, bodies[i].mass, bodies[i].position[0], 
            bodies[i].position[1], bodies[i].position[2],
            bodies[i].velocity[0], bodies[i].velocity[1], bodies[i].velocity[2]);
    }
    printf("\n");
}

int main() {
    CelestialBody bodies[MAX_BODIES];
    int bodyCount = 0;

    // Setting up celestial bodies
    snprintf(bodies[bodyCount].name, sizeof(bodies[bodyCount].name), "Earth");
    bodies[bodyCount].mass = 5.972e24; // kg
    bodies[bodyCount].position[0] = 0; bodies[bodyCount].position[1] = 0; bodies[bodyCount].position[2] = 0;
    bodies[bodyCount].velocity[0] = 0; bodies[bodyCount].velocity[1] = 0; bodies[bodyCount].velocity[2] = 0;
    bodyCount++;

    snprintf(bodies[bodyCount].name, sizeof(bodies[bodyCount].name), "Moon");
    bodies[bodyCount].mass = 7.348e22; // kg
    bodies[bodyCount].position[0] = 384400000; bodies[bodyCount].position[1] = 0; bodies[bodyCount].position[2] = 0; // distance from Earth in meters
    bodies[bodyCount].velocity[0] = 0; bodies[bodyCount].velocity[1] = 1022; bodies[bodyCount].velocity[2] = 0; // circular orbit velocity
    bodyCount++;

    // Simulation loop
    for (double t = 0; t < 10000; t += TIME_STEP) {
        double force[MAX_BODIES][3] = {0};

        // Calculate gravitational forces between all bodies
        for (int i = 0; i < bodyCount; i++) {
            for (int j = 0; j < bodyCount; j++) {
                if (i != j) {
                    double forceBetween[3];
                    calculateGravitationalForce(&bodies[i], &bodies[j], forceBetween);

                    for (int k = 0; k < 3; k++) {
                        force[i][k] += forceBetween[k];
                    }
                }
            }
        }

        // Update velocity and position of each body
        for (int i = 0; i < bodyCount; i++) {
            updateVelocity(&bodies[i], force[i]);
            updatePosition(&bodies[i], TIME_STEP);
        }

        // Print the state of the system at each step
        printState(bodies, bodyCount);
    }

    return 0;
}