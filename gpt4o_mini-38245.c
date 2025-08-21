//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_BODIES 5
#define TIME_STEP 0.01

typedef struct {
    double mass; // Mass of celestial body
    double x, y; // Position coordinates
    double vx, vy; // Velocity components
} Body;

Body bodies[NUM_BODIES];

void initializeBodies() {
    bodies[0] = (Body){5.972e24, 0.0, 0.0, 0.0, 0.0}; // Earth
    bodies[1] = (Body){7.348e22, 384400000.0, 0.0, 0.0, 1022.0}; // Moon
    bodies[2] = (Body){1.989e30, -1.496e11, 0.0, 0.0, 29780.0}; // Sun
    bodies[3] = (Body){6.4171e23, 2.279e11, 0.0, 0.0, 24070.0}; // Mars
    bodies[4] = (Body){3.3011e23, 5.791e10, 0.0, 0.0, 47400.0}; // Mercury
}

void calculateForces(double forces[][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        forces[i][0] = forces[i][1] = 0.0; // Reset forces
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                
                forces[i][0] += force * (dx / distance); // Force in x
                forces[i][1] += force * (dy / distance); // Force in y
            }
        }
    }
}

void updateVelocities(double forces[][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vx += (forces[i][0] / bodies[i].mass) * TIME_STEP;
        bodies[i].vy += (forces[i][1] / bodies[i].mass) * TIME_STEP;
    }
}

void updatePositions() {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

void printState(double time) {
    printf("Time: %.2f s\n", time);
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d -> Mass: %.2e kg, Position: (%.2e, %.2e), Velocity: (%.2e, %.2e)\n",
               i, bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

int main() {
    initializeBodies();
    double forces[NUM_BODIES][2];

    double totalTime = 10.0; // Simulate for 10 seconds
    for (double time = 0; time < totalTime; time += TIME_STEP) {
        calculateForces(forces);
        updateVelocities(forces);
        updatePositions();
        printState(time);
    }

    return 0;
}