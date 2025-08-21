//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11       // Gravitational constant
#define TIME_STEP 0.01      // Time step for simulation
#define NUM_BODIES 3        // Number of celestial bodies

typedef struct {
    double mass;            // Mass of the body (kg)
    double x;              // Current x position (m)
    double y;              // Current y position (m)
    double vx;             // Velocity in x direction (m/s)
    double vy;             // Velocity in y direction (m/s)
} Body;

void initializeBodies(Body bodies[]) {
    // Initialize celestial bodies
    bodies[0].mass = 5.972e24; // Earth
    bodies[0].x = 0;
    bodies[0].y = 0;
    bodies[0].vx = 0;
    bodies[0].vy = 0;

    bodies[1].mass = 7.348e22; // Moon
    bodies[1].x = 3.844e8;     // Distance from Earth
    bodies[1].y = 0;
    bodies[1].vx = 0;
    bodies[1].vy = 1022;        // Orbital velocity

    bodies[2].mass = 1.989e30; // Sun
    bodies[2].x = 1.496e11;    // Distance from Solar System center
    bodies[2].y = 0;
    bodies[2].vx = 0;
    bodies[2].vy = 29780;      // Orbital velocity around the galaxy
}

void computeForces(Body bodies[], double forces[][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        forces[i][0] = 0.0; // Reset force in x direction
        forces[i][1] = 0.0; // Reset force in y direction

        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                
                forces[i][0] += (force * dx / distance); // Force in x direction
                forces[i][1] += (force * dy / distance); // Force in y direction
            }
        }
    }
}

void updateBodies(Body bodies[], double forces[][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        // Update velocities
        bodies[i].vx += (forces[i][0] / bodies[i].mass) * TIME_STEP;
        bodies[i].vy += (forces[i][1] / bodies[i].mass) * TIME_STEP;
        
        // Update positions
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

void displayBodies(const Body bodies[]) {
    printf("Current positions and velocities:\n");
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: Position=(%.2e, %.2e), Velocity=(%.2f, %.2f)\n",
                i, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

int main() {
    Body bodies[NUM_BODIES];
    double forces[NUM_BODIES][2]; // Array to hold forces

    initializeBodies(bodies);

    const int totalSteps = 1000; // Number of iterations for simulation
    for (int step = 0; step < totalSteps; step++) {
        computeForces(bodies, forces);
        updateBodies(bodies, forces);
        displayBodies(bodies);
    }

    return 0;
}