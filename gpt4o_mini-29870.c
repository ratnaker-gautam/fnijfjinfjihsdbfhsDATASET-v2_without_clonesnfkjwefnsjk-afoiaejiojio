//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: thoughtful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11   // gravitational constant in m^3 kg^-1 s^-2
#define TIMESTEP 0.01   // time step in seconds
#define TOTALTIME 10.0  // total simulation time in seconds
#define NUM_BODIES 2    // number of bodies

typedef struct {
    double mass;      // mass of the body
    double pos[2];    // x, y position
    double vel[2];    // x, y velocity
} Body;

void initBodies(Body bodies[]) {
    // Initialize the first body (massive body)
    bodies[0].mass = 5.972e24; // Earth mass in kg
    bodies[0].pos[0] = 0.0; // Start at origin
    bodies[0].pos[1] = 0.0;
    bodies[0].vel[0] = 0.0;
    bodies[0].vel[1] = 0.0;

    // Initialize the second body (smaller body)
    bodies[1].mass = 7.348e22; // Moon mass in kg
    bodies[1].pos[0] = 3.844e8; // Start 384,400 km away on x-axis
    bodies[1].pos[1] = 0.0;
    bodies[1].vel[0] = 0.0;
    bodies[1].vel[1] = 1.022e3; // initial tangential velocity (m/s)
}

void updateBody(Body* body, double fx, double fy) {
    // Calculate acceleration
    double ax = fx / body->mass;
    double ay = fy / body->mass;

    // Update velocity
    body->vel[0] += ax * TIMESTEP;
    body->vel[1] += ay * TIMESTEP;

    // Update position
    body->pos[0] += body->vel[0] * TIMESTEP;
    body->pos[1] += body->vel[1] * TIMESTEP;
}

void calculateForces(Body bodies[], double forces[][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        forces[i][0] = 0.0; // Reset forces
        forces[i][1] = 0.0;
    }
    
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                // Calculate distance vector
                double dx = bodies[j].pos[0] - bodies[i].pos[0];
                double dy = bodies[j].pos[1] - bodies[i].pos[1];
                double distance = sqrt(dx * dx + dy * dy);
                double force = G * bodies[i].mass * bodies[j].mass / (distance * distance);
                
                // Calculate components of the force
                forces[i][0] += force * (dx / distance);
                forces[i][1] += force * (dy / distance);
            }
        }
    }
}

void printPositions(Body bodies[], double time) {
    printf("Time: %.2f s\n", time);
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d Position: (%.2e, %.2e) m\n", i + 1, bodies[i].pos[0], bodies[i].pos[1]);
    }
    printf("\n");
}

int main() {
    Body bodies[NUM_BODIES];
    double forces[NUM_BODIES][2];
    
    initBodies(bodies);
    
    double currentTime = 0.0;
    while (currentTime <= TOTALTIME) {
        calculateForces(bodies, forces);
        for (int i = 0; i < NUM_BODIES; i++) {
            updateBody(&bodies[i], forces[i][0], forces[i][1]);
        }
        printPositions(bodies, currentTime);
        currentTime += TIMESTEP;
    }

    return 0;
}