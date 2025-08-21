//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIMESTEP 0.01 // Time step for simulation
#define NUM_BODIES 5 // Number of celestial bodies

typedef struct {
    double mass;      // Mass of the body
    double pos[3];    // Position (x, y, z)
    double vel[3];    // Velocity (vx, vy, vz)
} Body;

void initializeBodies(Body bodies[]) {
    // Initializing celestial bodies
    bodies[0] = (Body){5.972e24, {0, 0, 0}, {0, 0, 0}};     // Earth
    bodies[1] = (Body){7.348e22, {384400000, 0, 0}, {0, 1022, 0}}; // Moon
    bodies[2] = (Body){1.989e30, {147100000000, 0, 0}, {0, 29800, 0}}; // Sun
    bodies[3] = (Body){6.419e23, {227940000000, 0, 0}, {0, 24077, 0}}; // Mars
    bodies[4] = (Body){3.301e23, {57910000000, 0, 0}, {0, 47000, 0}}; // Mercury
}

void calculateForces(Body bodies[], double forces[][3]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < 3; j++) {
            forces[i][j] = 0.0; // Initialize forces to zero
        }
    }

    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].pos[0] - bodies[i].pos[0];
                double dy = bodies[j].pos[1] - bodies[i].pos[1];
                double dz = bodies[j].pos[2] - bodies[i].pos[2];
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force = (G * bodies[i].mass * bodies[j].mass) / (r * r);
                
                forces[i][0] += force * (dx / r);
                forces[i][1] += force * (dy / r);
                forces[i][2] += force * (dz / r);
            }
        }
    }
}

void updatePositions(Body bodies[], double forces[][3]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < 3; j++) {
            // Update velocity and position using simple Euler integration
            bodies[i].vel[j] += (forces[i][j] / bodies[i].mass) * TIMESTEP;
            bodies[i].pos[j] += bodies[i].vel[j] * TIMESTEP;
        }
    }
}

void printPositions(Body bodies[]) {
    printf("Current positions of celestial bodies:\n");
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: Position -> (%e, %e, %e)\n", i, bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2]);
    }
}

int main() {
    Body bodies[NUM_BODIES];
    double forces[NUM_BODIES][3];

    initializeBodies(bodies);

    for (int t = 0; t < 1000; t++) { // Simulate for 1000 time steps
        calculateForces(bodies, forces);
        updatePositions(bodies, forces);
        printPositions(bodies);
        usleep(100000); // Sleep for 0.1 second to visualize movement
    }

    return 0;
}