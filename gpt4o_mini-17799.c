//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1 // Time step in seconds
#define NUM_BODIES 3 // Number of celestial bodies
#define SIMULATION_TIME 10 // Total simulation time in seconds

// Structure to represent a celestial body
typedef struct {
    double mass; // Mass of the body
    double x;    // x position
    double y;    // y position
    double vx;   // x velocity
    double vy;   // y velocity
} Body;

// Function to calculate the distance between two bodies
double distance(Body a, Body b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to update the bodies' positions based on gravitational forces
void updateBodies(Body bodies[]) {
    // Temporary velocity arrays
    double vx[NUM_BODIES] = {0};
    double vy[NUM_BODIES] = {0};

    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dist = distance(bodies[i], bodies[j]);
                double force = (G * bodies[i].mass * bodies[j].mass) / (dist * dist);
                double ax = force * (bodies[j].x - bodies[i].x) / bodies[i].mass;
                double ay = force * (bodies[j].y - bodies[i].y) / bodies[i].mass;

                vx[i] += ax * TIME_STEP;
                vy[i] += ay * TIME_STEP;
            }
        }
    }

    // Update positions based on velocities
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vx += vx[i];
        bodies[i].vy += vy[i];
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

// Function to print the state of the simulation
void printState(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: Mass = %.2e kg, Position = (%.2f, %.2f), Velocity = (%.2f, %.2f)\n",
               i, bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

int main() {
    // Define the bodies
    Body bodies[NUM_BODIES] = {
        {5.972e24, 0.0, 0.0, 0.0, 0.0},   // Earth
        {1.989e30, 1.496e11, 0.0, 0.0, 29780.0}, // Sun
        {7.348e22, 3.844e8, 0.0, 0.0, 1022.0} // Moon
    };

    // Run the simulation
    for (int t = 0; t <= SIMULATION_TIME; t += TIME_STEP) {
        printf("Time: %d seconds\n", t);
        printState(bodies);
        updateBodies(bodies);
        usleep(100000); // Sleep for a short time to slow the output
    }

    return 0;
}