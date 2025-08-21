//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time step for simulation
#define MAX_BODY 100 // Maximum number of celestial bodies

typedef struct {
    double x, y; // Position
    double vx, vy; // Velocity
    double mass; // Mass
} Body;

Body bodies[MAX_BODY];
int bodyCount = 0;

void addBody(double x, double y, double vx, double vy, double mass) {
    if (bodyCount < MAX_BODY) {
        bodies[bodyCount].x = x;
        bodies[bodyCount].y = y;
        bodies[bodyCount].vx = vx;
        bodies[bodyCount].vy = vy;
        bodies[bodyCount].mass = mass;
        bodyCount++;
    } else {
        printf("Maximum body limit reached!\n");
    }
}

void updateForces(double* fx, double* fy) {
    for (int i = 0; i < bodyCount; i++) {
        fx[i] = 0;
        fy[i] = 0;
        for (int j = 0; j < bodyCount; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance != 0) {
                    double force = G * bodies[i].mass * bodies[j].mass / (distance * distance);
                    fx[i] += force * (dx / distance);
                    fy[i] += force * (dy / distance);
                }
            }
        }
    }
}

void updateBodies(double* fx, double* fy) {
    for (int i = 0; i < bodyCount; i++) {
        bodies[i].vx += fx[i] / bodies[i].mass * TIME_STEP;
        bodies[i].vy += fy[i] / bodies[i].mass * TIME_STEP;
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

void printPositions() {
    for (int i = 0; i < bodyCount; i++) {
        printf("Body %d: Position (%.2f, %.2f) Velocity (%.2f, %.2f)\n", 
            i+1, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
}

int main() {
    // Initialize bodies
    addBody(0.0, 0.0, 0.0, 0.0, 1.989e30); // Sun
    addBody(1.496e11, 0.0, 0.0, 29780, 5.972e24); // Earth
    addBody(2.279e11, 0.0, 0.0, 24100, 6.417e23); // Mars

    double fx[MAX_BODY];
    double fy[MAX_BODY];

    // Simulation loop
    while (1) {
        updateForces(fx, fy);
        updateBodies(fx, fy);
        printPositions();
        usleep(100000); // Sleep for 0.1 second for better visualization
    }

    return 0;
}