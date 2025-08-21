//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11  // Gravitational constant
#define TIMESTEP 0.01  // Time step for the simulation
#define NUM_BODIES 5   // Number of bodies in the simulation

typedef struct {
    char name[20];
    double mass;      // Mass in kg
    double x, y;      // Position in meters
    double vx, vy;    // Velocity in meters per second
} Body;

void initialize_bodies(Body bodies[NUM_BODIES]) {
    // Initialize body properties
    strcpy(bodies[0].name, "Earth");
    bodies[0].mass = 5.972e24;
    bodies[0].x = 0.0;
    bodies[0].y = 0.0;
    bodies[0].vx = 0.0;
    bodies[0].vy = 0.0;

    strcpy(bodies[1].name, "Moon");
    bodies[1].mass = 7.34767309e22;
    bodies[1].x = 384400000.0;
    bodies[1].y = 0.0;
    bodies[1].vx = 0.0;
    bodies[1].vy = 1022.0;

    strcpy(bodies[2].name, "Mars");
    bodies[2].mass = 6.4171e23;
    bodies[2].x = 227940000000.0;
    bodies[2].y = 0.0;
    bodies[2].vx = 0.0;
    bodies[2].vy = 24077.0;

    strcpy(bodies[3].name, "Venus");
    bodies[3].mass = 4.8675e24;
    bodies[3].x = 108200000000.0;
    bodies[3].y = 0.0;
    bodies[3].vx = 0.0;
    bodies[3].vy = 35020.0;

    strcpy(bodies[4].name, "Jupiter");
    bodies[4].mass = 1.8982e27;
    bodies[4].x = 778500000000.0;
    bodies[4].y = 0.0;
    bodies[4].vx = 0.0;
    bodies[4].vy = 13070.0;
}

void update_positions(Body bodies[NUM_BODIES]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * TIMESTEP;
        bodies[i].y += bodies[i].vy * TIMESTEP;
    }
}

void calculate_forces(Body bodies[NUM_BODIES], double forces[NUM_BODIES][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        forces[i][0] = 0.0; // reset force in x direction
        forces[i][1] = 0.0; // reset force in y direction
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance_squared = dx * dx + dy * dy;
                double force_magnitude = (G * bodies[i].mass * bodies[j].mass) / distance_squared;
                forces[i][0] += (force_magnitude * dx) / sqrt(distance_squared);
                forces[i][1] += (force_magnitude * dy) / sqrt(distance_squared);
            }
        }
    }
}

void update_velocities(Body bodies[NUM_BODIES], double forces[NUM_BODIES][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vx += (forces[i][0] / bodies[i].mass) * TIMESTEP;
        bodies[i].vy += (forces[i][1] / bodies[i].mass) * TIMESTEP;
    }
}

void print_bodies(Body bodies[NUM_BODIES]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body: %s | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n",
               bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

int main() {
    Body bodies[NUM_BODIES];
    double forces[NUM_BODIES][2];
    
    initialize_bodies(bodies);
    
    const int iterations = 1000; // Number of simulation iterations

    for (int t = 0; t < iterations; t++) {
        calculate_forces(bodies, forces);
        update_velocities(bodies, forces);
        update_positions(bodies);
        printf("Iteration %d:\n", t + 1);
        print_bodies(bodies);
        usleep(100000); // Sleep for 0.1 seconds to slow down output
    }

    return 0;
}