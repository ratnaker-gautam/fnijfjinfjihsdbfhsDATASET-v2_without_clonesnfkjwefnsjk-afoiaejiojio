//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // gravitational constant
#define NUM_BODIES 5  // number of celestial bodies
#define SIMULATION_STEPS 1000  // steps in the simulation
#define TIME_STEP 0.01 // time increment for each step

typedef struct {
    double mass;       // mass of the celestial body
    double x, y;      // current position
    double vx, vy;    // current velocity
} Body;

void initializeBodies(Body bodies[]) {
    // Initialize bodies with random positions and velocities
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = (rand() % 500 + 1) * 1e24;  // random mass between 1e24 and 5e26 kg
        bodies[i].x = (rand() % 800 - 400); // random x position in [-400, 400]
        bodies[i].y = (rand() % 800 - 400); // random y position in [-400, 400]
        bodies[i].vx = (rand() % 200 - 100) * 1e3; // random velocity in trajectory
        bodies[i].vy = (rand() % 200 - 100) * 1e3; // random velocity in trajectory
    }
}

void printStates(Body bodies[], int step) {
    printf("Step %d:\n", step);
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: Mass = %.2e kg, Position = (%.2f, %.2f), Velocity = (%.2f, %.2f)\n", 
                i, bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

void updatePositions(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

void updateVelocities(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        double ax = 0.0, ay = 0.0;  // acceleration due to gravity
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance > 0) {
                    double force = G * (bodies[i].mass * bodies[j].mass) / (distance * distance);
                    ax += force * (dx / distance) / bodies[i].mass;
                    ay += force * (dy / distance) / bodies[i].mass;
                }
            }
        }
        bodies[i].vx += ax * TIME_STEP;
        bodies[i].vy += ay * TIME_STEP;
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    Body bodies[NUM_BODIES];
    
    initializeBodies(bodies);
    
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printStates(bodies, step);
        updateVelocities(bodies);
        updatePositions(bodies);
    }

    return 0;
}