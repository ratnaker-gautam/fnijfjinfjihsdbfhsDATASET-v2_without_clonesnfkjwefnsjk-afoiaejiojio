//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11  // Gravitational constant
#define NUM_CELESTIAL_BODIES 5

// Structure to hold the properties of celestial bodies
typedef struct {
    char name[20];
    double mass;  // in kg
    double x;     // x position in meters
    double y;     // y position in meters
    double vx;    // x velocity in m/s
    double vy;    // y velocity in m/s
} CelestialBody;

// Function to calculate the gravitational force between two bodies
void calculateGravity(CelestialBody *a, CelestialBody *b, double *fx, double *fy) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double distance = sqrt(dx * dx + dy * dy);
    if (distance < 1e-3) distance = 1e-3;  // Avoid division by zero

    double force = (G * a->mass * b->mass) / (distance * distance);
    *fx = force * (dx / distance);
    *fy = force * (dy / distance);
}

// Function to update the position and velocity of a celestial body
void updateBody(CelestialBody *body, double tx, double ty, double timeStep) {
    body->vx += tx / body->mass * timeStep;
    body->vy += ty / body->mass * timeStep;
    body->x += body->vx * timeStep;
    body->y += body->vy * timeStep;
}

// Function to print the state of all celestial bodies
void printBodies(CelestialBody bodies[], int size) {
    printf("Currently Simulating Celestial Bodies:\n");
    for (int i = 0; i < size; i++) {
        printf("%s -> Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
               bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

// Main simulation function
void simulateGravity(CelestialBody bodies[], int size, double timeStep, int iterations) {
    for (int t = 0; t < iterations; t++) {
        double fx[NUM_CELESTIAL_BODIES] = {0};
        double fy[NUM_CELESTIAL_BODIES] = {0};

        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (i != j) {
                    double forceX, forceY;
                    calculateGravity(&bodies[i], &bodies[j], &forceX, &forceY);
                    fx[i] += forceX;
                    fy[i] += forceY;
                }
            }
        }

        for (int i = 0; i < size; i++) {
            updateBody(&bodies[i], fx[i], fy[i], timeStep);
        }

        printBodies(bodies, size);
        usleep(100000); // Sleep to simulate real-time progression
    }
}

int main() {
    srand(time(NULL));

    CelestialBody celestialBodies[NUM_CELESTIAL_BODIES] = {
        {"Earth", 5.972e24, 0, 0, 0, 0},
        {"Moon", 7.34767309e22, 384400000, 0, 0, 1022},
        {"Mars", 6.4171e23, 227940000000, 0, 0, 24077},
        {"Venus", 4.8675e24, 108200000000, 0, 0, 35000},
        {"Jupiter", 1.898e27, 778500000000, 0, 0, 13000}
    };

    double timeStep = 1.0; // Time step in seconds
    int iterations = 1000;  // Number of iterations to simulate

    simulateGravity(celestialBodies, NUM_CELESTIAL_BODIES, timeStep, iterations);

    return 0;
}