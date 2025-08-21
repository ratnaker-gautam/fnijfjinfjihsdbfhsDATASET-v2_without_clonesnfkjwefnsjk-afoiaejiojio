//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.141592653589793
#define NUM_BODIES 5

typedef struct {
    double mass; // in kg
    double radius; // in meters
    double x; // position x coordinate
    double y; // position y coordinate
    double vx; // velocity x component
    double vy; // velocity y component
} CelestialBody;

void initializeBodies(CelestialBody bodies[]) {
    // Initialize celestial bodies with random properties

    srand(time(NULL));

    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = (rand() % 100 + 1) * 1e24; // random mass between 1e24 and 1e26 kg
        bodies[i].radius = 6371e3; // average radius of Earth in meters
        
        bodies[i].x = (rand() % 2000 - 1000) * 1e3; // random x position within ±1000 km
        bodies[i].y = (rand() % 2000 - 1000) * 1e3; // random y position within ±1000 km

        bodies[i].vx = (rand() % 200 - 100) * 1; // random x velocity
        bodies[i].vy = (rand() % 200 - 100) * 1; // random y velocity
    }
}

void printBodies(const CelestialBody bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d:\n", i + 1);
        printf(" - Mass: %e kg\n", bodies[i].mass);
        printf(" - Position: (%.2f, %.2f) m\n", bodies[i].x, bodies[i].y);
        printf(" - Velocity: (%.2f, %.2f) m/s\n", bodies[i].vx, bodies[i].vy);
        printf("\n");
    }
}

void updateVelocities(CelestialBody bodies[], double dt) {
    // Update the velocities based on gravitational forces

    double ax[NUM_BODIES] = {0};
    double ay[NUM_BODIES] = {0};

    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);

                if (distance > 0) {
                    double force = G * bodies[i].mass * bodies[j].mass / (distance * distance);
                    ax[i] += force * dx / (distance * bodies[i].mass);
                    ay[i] += force * dy / (distance * bodies[i].mass);
                }
            }
        }
    }

    // Update velocities
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vx += ax[i] * dt;
        bodies[i].vy += ay[i] * dt;
    }
}

void updatePositions(CelestialBody bodies[], double dt) {
    // Update positions based on current velocities

    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }
}

void simulate(double duration, double dt) {
    CelestialBody bodies[NUM_BODIES];
    initializeBodies(bodies);

    int steps = (int)(duration / dt);

    for (int step = 0; step < steps; step++) {
        printf("Time: %.2f seconds\n", step * dt);
        printBodies(bodies);

        updateVelocities(bodies, dt);
        updatePositions(bodies, dt);

        printf("---------------------------------\n");
    }
}

int main() {
    double duration = 10; // seconds of simulation
    double dt = 0.5; // time increment for simulation

    simulate(duration, dt);

    return 0;
}