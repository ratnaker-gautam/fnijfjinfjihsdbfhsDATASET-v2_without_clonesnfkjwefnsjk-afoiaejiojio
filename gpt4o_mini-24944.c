//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1.0 // Time step in seconds
#define NUM_BODIES 2 // Number of celestial bodies

typedef struct {
    double mass; // Mass of the body (kg)
    double pos[3]; // Position (x, y, z) in meters
    double vel[3]; // Velocity (vx, vy, vz) in meters/second
} Body;

void initializeBodies(Body bodies[]) {
    // Initialize the first body (e.g., Sun)
    bodies[0].mass = 1.989e30; // Mass of Sun in kg
    bodies[0].pos[0] = 0.0; // x position
    bodies[0].pos[1] = 0.0; // y position
    bodies[0].pos[2] = 0.0; // z position
    bodies[0].vel[0] = 0.0; // x velocity
    bodies[0].vel[1] = 0.0; // y velocity
    bodies[0].vel[2] = 0.0; // z velocity

    // Initialize the second body (e.g., Earth)
    bodies[1].mass = 5.972e24; // Mass of Earth in kg
    bodies[1].pos[0] = 1.496e11; // x position (1 Astronomical Unit)
    bodies[1].pos[1] = 0.0; // y position
    bodies[1].pos[2] = 0.0; // z position
    bodies[1].vel[0] = 0.0; // x velocity
    bodies[1].vel[1] = 29.78e3; // y velocity (speed of Earth)
    bodies[1].vel[2] = 0.0; // z velocity
}

void updateBodies(Body bodies[]) {
    double force[3], distance, acceleration[3];
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = i + 1; j < NUM_BODIES; j++) {
            // Calculate the distance between the two bodies
            distance = sqrt(pow(bodies[j].pos[0] - bodies[i].pos[0], 2) +
                            pow(bodies[j].pos[1] - bodies[i].pos[1], 2) +
                            pow(bodies[j].pos[2] - bodies[i].pos[2], 2));

            // Calculate gravitational force
            double F = G * (bodies[i].mass * bodies[j].mass) / (distance * distance);

            // Calculate force components
            force[0] = F * (bodies[j].pos[0] - bodies[i].pos[0]) / distance;
            force[1] = F * (bodies[j].pos[1] - bodies[i].pos[1]) / distance;
            force[2] = F * (bodies[j].pos[2] - bodies[i].pos[2]) / distance;

            // Calculate acceleration due to force
            acceleration[0] = force[0] / bodies[i].mass;
            acceleration[1] = force[1] / bodies[i].mass;
            acceleration[2] = force[2] / bodies[i].mass;

            // Update velocity and position
            bodies[i].vel[0] += acceleration[0] * TIME_STEP;
            bodies[i].vel[1] += acceleration[1] * TIME_STEP;
            bodies[i].vel[2] += acceleration[2] * TIME_STEP;

            bodies[i].pos[0] += bodies[i].vel[0] * TIME_STEP;
            bodies[i].pos[1] += bodies[i].vel[1] * TIME_STEP;
            bodies[i].pos[2] += bodies[i].vel[2] * TIME_STEP;
        }
    }
}

void printPositions(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d -> Position: (%.2e, %.2e, %.2e) meters\n", i, 
            bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2]);
    }
}

int main() {
    Body bodies[NUM_BODIES];
    initializeBodies(bodies);
    
    printf("Starting simulation...\n");
    
    for (int t = 0; t < 1000; t++) {
        printf("\nTime: %d seconds\n", t);
        printPositions(bodies);
        updateBodies(bodies);
        usleep(100000); // Sleep for 0.1 seconds for better visibility
    }
    
    return 0;
}