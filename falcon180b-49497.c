//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant
#define PI 3.14159265358979323846
#define NUM_BODIES 1000 // Number of celestial bodies
#define TIME_STEP 0.01 // Time step for simulation

// Struct for celestial body
typedef struct {
    double x, y, z, vx, vy, vz, mass;
} Body;

// Function to calculate gravitational force between two bodies
void calculateForces(Body bodies[], int numBodies, double dt) {
    for (int i = 0; i < numBodies; i++) {
        for (int j = i + 1; j < numBodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r = sqrt(dx*dx + dy*dy + dz*dz);

            if (r > 0) {
                double forceMagnitude = G * bodies[i].mass * bodies[j].mass / (r*r);
                double forceX = forceMagnitude * dx / r;
                double forceY = forceMagnitude * dy / r;
                double forceZ = forceMagnitude * dz / r;

                bodies[i].vx -= forceX * dt;
                bodies[i].vy -= forceY * dt;
                bodies[i].vz -= forceZ * dt;

                bodies[j].vx += forceX * dt;
                bodies[j].vy += forceY * dt;
                bodies[j].vz += forceZ * dt;
            }
        }
    }
}

// Function to update position and velocity of celestial bodies
void updateBodies(Body bodies[], int numBodies, double dt) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

int main() {
    srand(time(NULL));

    // Initialize celestial bodies
    Body bodies[NUM_BODIES];
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = rand() % 1000 - 500;
        bodies[i].y = rand() % 1000 - 500;
        bodies[i].z = rand() % 1000 - 500;
        bodies[i].vx = rand() % 10 - 5;
        bodies[i].vy = rand() % 10 - 5;
        bodies[i].vz = rand() % 10 - 5;
        bodies[i].mass = rand() % 1000 + 1;
    }

    // Simulation loop
    while (1) {
        calculateForces(bodies, NUM_BODIES, TIME_STEP);
        updateBodies(bodies, NUM_BODIES, TIME_STEP);

        // Clear screen and redraw celestial bodies
        system("clear");
        for (int i = 0; i < NUM_BODIES; i++) {
            printf("%.2f %.2f %.2f\n", bodies[i].x, bodies[i].y, bodies[i].z);
        }
        sleep(1);
    }

    return 0;
}