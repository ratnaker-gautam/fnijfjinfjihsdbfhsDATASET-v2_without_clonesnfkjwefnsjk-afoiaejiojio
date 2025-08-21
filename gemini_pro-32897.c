//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITATIONAL_CONSTANT 6.674e-11
#define SIMULATION_TIME_STEP 3600

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

int main() {
    // Initialize the bodies
    Body sun = {1.989e30, 0, 0, 0, 0, 0, 0};
    Body earth = {5.972e24, 1.5e11, 0, 0, 0, 30000, 0};
    Body moon = {7.348e22, 3.84e8, 0, 0, 0, 1022, 0};
    Body mars = {6.417e23, 2.28e11, 0, 0, 0, 24000, 0};
    Body venus = {4.867e24, 1.08e11, 0, 0, 0, 35000, 0};

    // Create an array of the bodies
    Body bodies[] = {sun, earth, moon, mars, venus};
    int num_bodies = sizeof(bodies) / sizeof(Body);

    // Set up the simulation
    double time = 0;
    double dt = SIMULATION_TIME_STEP;

    // Run the simulation
    while (time < 1e8) {
        // Calculate the gravitational forces between the bodies
        for (int i = 0; i < num_bodies; i++) {
            for (int j = i + 1; j < num_bodies; j++) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = GRAVITATIONAL_CONSTANT * bodies[i].mass * bodies[j].mass / (distance * distance);
                bodies[i].vx += force * dx / distance * dt;
                bodies[i].vy += force * dy / distance * dt;
                bodies[i].vz += force * dz / distance * dt;
                bodies[j].vx -= force * dx / distance * dt;
                bodies[j].vy -= force * dy / distance * dt;
                bodies[j].vz -= force * dz / distance * dt;
            }
        }

        // Update the positions of the bodies
        for (int i = 0; i < num_bodies; i++) {
            bodies[i].x += bodies[i].vx * dt;
            bodies[i].y += bodies[i].vy * dt;
            bodies[i].z += bodies[i].vz * dt;
        }

        // Print the positions of the bodies
        printf("Time: %e\n", time);
        for (int i = 0; i < num_bodies; i++) {
            printf("Body %d: (%.2e, %.2e, %.2e)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
        }

        // Increment the time
        time += dt;
    }

    return 0;
}