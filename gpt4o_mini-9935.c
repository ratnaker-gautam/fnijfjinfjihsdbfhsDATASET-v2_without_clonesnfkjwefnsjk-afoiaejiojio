//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11   // Gravitational constant
#define TIME_STEP 0.1   // Time step for simulation
#define NUM_BODIES 3    // Number of celestial bodies

typedef struct {
    double mass;       // Mass of the body
    double position[3]; // Position in 3D space: x, y, z
    double velocity[3]; // Velocity in 3D space: vx, vy, vz
} Body;

void initializeBodies(Body bodies[]) {
    // Initialize the positions and masses of the bodies
    bodies[0].mass = 5.972e24; // Earth
    bodies[0].position[0] = 0.0; // x position
    bodies[0].position[1] = 0.0; // y position
    bodies[0].position[2] = 0.0; // z position
    bodies[0].velocity[0] = 0.0; // x velocity
    bodies[0].velocity[1] = 0.0; // y velocity
    bodies[0].velocity[2] = 0.0; // z velocity

    bodies[1].mass = 7.348e22; // Moon
    bodies[1].position[0] = 3.84e8; // x position (3.84e8 m from Earth)
    bodies[1].position[1] = 0.0; // y position
    bodies[1].position[2] = 0.0; // z position
    bodies[1].velocity[0] = 0.0; // x velocity
    bodies[1].velocity[1] = 1022.0; // y velocity (approximate)
    bodies[1].velocity[2] = 0.0; // z velocity

    bodies[2].mass = 1.989e30; // Sun
    bodies[2].position[0] = 1.496e11; // x position (1 AU from Earth)
    bodies[2].position[1] = 0.0; // y position
    bodies[2].position[2] = 0.0; // z position
    bodies[2].velocity[0] = 0.0; // x velocity
    bodies[2].velocity[1] = 0.0; // y velocity
    bodies[2].velocity[2] = 0.0; // z velocity
}

void updateVelocity(Body *bodies, int index) {
    for (int i = 0; i < NUM_BODIES; i++) {
        if (i != index) {
            double dx = bodies[i].position[0] - bodies[index].position[0];
            double dy = bodies[i].position[1] - bodies[index].position[1];
            double dz = bodies[i].position[2] - bodies[index].position[2];
            double distance = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * bodies[index].mass * bodies[i].mass / (distance * distance);
            double acceleration = force / bodies[index].mass; // a = F/m
            
            // Update velocity based on acceleration
            bodies[index].velocity[0] += acceleration * (dx/distance) * TIME_STEP;
            bodies[index].velocity[1] += acceleration * (dy/distance) * TIME_STEP;
            bodies[index].velocity[2] += acceleration * (dz/distance) * TIME_STEP;
        }
    }
}

void updatePosition(Body *bodies) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].position[0] += bodies[i].velocity[0] * TIME_STEP;
        bodies[i].position[1] += bodies[i].velocity[1] * TIME_STEP;
        bodies[i].position[2] += bodies[i].velocity[2] * TIME_STEP;
    }
}

void printBodies(Body *bodies) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d:\n", i + 1);
        printf(" Mass: %e kg\n", bodies[i].mass);
        printf(" Position: (%.2e, %.2e, %.2e) m\n", bodies[i].position[0], bodies[i].position[1], bodies[i].position[2]);
        printf(" Velocity: (%.2f, %.2f, %.2f) m/s\n\n", bodies[i].velocity[0], bodies[i].velocity[1], bodies[i].velocity[2]);
    }
}

int main() {
    Body bodies[NUM_BODIES];
    initializeBodies(bodies);

    for (int t = 0; t < 1000; t++) {
        printf("Time: %.2f s\n", t * TIME_STEP);
        for (int i = 0; i < NUM_BODIES; i++) {
            updateVelocity(bodies, i);
        }
        updatePosition(bodies);
        printBodies(bodies);
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}