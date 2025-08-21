//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time step for simulation
#define MAX_BODIES 100 // Maximum number of bodies in the simulation

typedef struct {
    double mass; // Mass in kg
    double x, y; // Position in meters
    double vx, vy; // Velocity in meters per second
} Body;

Body bodies[MAX_BODIES];
int numBodies = 0;

void addBody(double mass, double x, double y, double vx, double vy) {
    if (numBodies < MAX_BODIES) {
        bodies[numBodies].mass = mass;
        bodies[numBodies].x = x;
        bodies[numBodies].y = y;
        bodies[numBodies].vx = vx;
        bodies[numBodies].vy = vy;
        numBodies++;
    } else {
        printf("Maximum number of bodies reached.\n");
    }
}

void computeForces(double fx[MAX_BODIES], double fy[MAX_BODIES]) {
    for (int i = 0; i < numBodies; i++) {
        fx[i] = 0;
        fy[i] = 0;
        for (int j = 0; j < numBodies; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double r = sqrt(dx * dx + dy * dy);
                double force = (G * bodies[i].mass * bodies[j].mass) / (r * r);
                fx[i] += force * (dx / r);
                fy[i] += force * (dy / r);
            }
        }
    }
}

void updatePositionsAndVelocities(double fx[MAX_BODIES], double fy[MAX_BODIES]) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].vx += (fx[i] / bodies[i].mass) * TIME_STEP;
        bodies[i].vy += (fy[i] / bodies[i].mass) * TIME_STEP;
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

void printState() {
    printf("Body states:\n");
    for (int i = 0; i < numBodies; i++) {
        printf("Body %d: mass=%.2e kg, position=(%.2f, %.2f) m, velocity=(%.2f, %.2f) m/s\n",
               i, bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

int main() {
    // Initialize bodies (Example: Sun and Earth)
    addBody(1.989e30, 0.0, 0.0, 0.0, 0.0);  // Sun
    addBody(5.972e24, 1.496e11, 0.0, 0.0, 29783.0);  // Earth

    // Main simulation loop
    while (1) {
        double fx[MAX_BODIES], fy[MAX_BODIES];

        computeForces(fx, fy);
        updatePositionsAndVelocities(fx, fy);
        printState();

        // Pause for a short while for visualization
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}