//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 3600 // One hour in seconds
#define NUM_BODIES 3   // Number of celestial bodies
#define SIMULATION_TIME 24 // Simulate for 24 hours

typedef struct {
    double mass; // Mass of the body in kg
    double position[2]; // Position in 2D space (x, y)
    double velocity[2]; // Velocity in 2D space (vx, vy)
} Body;

void initializeBodies(Body bodies[]) {
    // Initialize celestial bodies with mass, initial position, and initial velocity
    bodies[0].mass = 5.972e24; // Earth
    bodies[0].position[0] = 0.0; // X position
    bodies[0].position[1] = 0.0; // Y position
    bodies[0].velocity[0] = 0.0; // X velocity
    bodies[0].velocity[1] = 0.0; // Y velocity
    
    bodies[1].mass = 7.348e22; // Moon
    bodies[1].position[0] = 384400000.0; // 384,400 km from Earth
    bodies[1].position[1] = 0.0; // Y position
    bodies[1].velocity[0] = 0.0; // X velocity
    bodies[1].velocity[1] = 1022.0; // Approx. orbit speed in m/s
    
    bodies[2].mass = 1.989e30; // Sun
    bodies[2].position[0] = -1.496e11; // -1 AU in meters
    bodies[2].position[1] = 0.0; // Y position
    bodies[2].velocity[0] = 0.0; // X velocity
    bodies[2].velocity[1] = 29800.0; // Approx. orbit speed in m/s
}

void updateBodies(Body bodies[]) {
    // Update positions based on velocities and gravitational interactions
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].position[0] - bodies[i].position[0];
                double dy = bodies[j].position[1] - bodies[i].position[1];
                double distance = sqrt(dx * dx + dy * dy);
                
                // Calculate gravitational force
                double force = G * bodies[i].mass * bodies[j].mass / (distance * distance);
                double ax = force * dx / (distance * bodies[i].mass); // Acceleration in x
                double ay = force * dy / (distance * bodies[i].mass); // Acceleration in y
                
                // Update velocities
                bodies[i].velocity[0] += ax * TIME_STEP;
                bodies[i].velocity[1] += ay * TIME_STEP;
            }
        }
    }

    // Update positions based on velocities
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].position[0] += bodies[i].velocity[0] * TIME_STEP;
        bodies[i].position[1] += bodies[i].velocity[1] * TIME_STEP;
    }
}

void printState(Body bodies[], int timeStep) {
    printf("Time: %d hours\n", timeStep);
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: Position = (%.2e, %.2e), Velocity = (%.2e, %.2e)\n", 
               i, bodies[i].position[0], bodies[i].position[1], 
               bodies[i].velocity[0], bodies[i].velocity[1]);
    }
    printf("\n");
}

int main() {
    Body bodies[NUM_BODIES];
    initializeBodies(bodies);

    for (int timeStep = 0; timeStep <= SIMULATION_TIME; timeStep += TIME_STEP) {
        printState(bodies, timeStep);
        updateBodies(bodies);
        usleep(50000); // Sleep for 50 ms to slow down output for demonstration
    }

    return 0;
}