//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11  // gravitational constant
#define NUM_BODIES 5  // number of celestial bodies
#define TIME_STEP 1   // simulation time step in seconds
#define SIMULATION_TIME 3600  // total simulation time in seconds

typedef struct {
    char name[20];
    double mass;          // mass in kg
    double position[3];   // position in meters (x, y, z)
    double velocity[3];   // velocity in m/s (vx, vy, vz)
} Body;

void initialize_bodies(Body *bodies) {
    // Initialize celestial bodies with names, masses, positions, and velocities
    strcpy(bodies[0].name, "Earth");
    bodies[0].mass = 5.972e24;
    bodies[0].position[0] = 0.0;   bodies[0].position[1] = 0.0;   bodies[0].position[2] = 0.0;
    bodies[0].velocity[0] = 0.0;   bodies[0].velocity[1] = 0.0;   bodies[0].velocity[2] = 0.0;

    strcpy(bodies[1].name, "Moon");
    bodies[1].mass = 7.348e22;
    bodies[1].position[0] = 384400000.0; bodies[1].position[1] = 0.0;  bodies[1].position[2] = 0.0;
    bodies[1].velocity[0] = 0.0;   bodies[1].velocity[1] = 1022.0; bodies[1].velocity[2] = 0.0;

    strcpy(bodies[2].name, "Mars");
    bodies[2].mass = 0.64171e24;
    bodies[2].position[0] = 227940000000.0; bodies[2].position[1] = 0.0; bodies[2].position[2] = 0.0;
    bodies[2].velocity[0] = 0.0;   bodies[2].velocity[1] = 24077.0; bodies[2].velocity[2] = 0.0;

    strcpy(bodies[3].name, "Venus");
    bodies[3].mass = 4.8675e24;
    bodies[3].position[0] = 108200000000.0; bodies[3].position[1] = 0.0; bodies[3].position[2] = 0.0;
    bodies[3].velocity[0] = 0.0;   bodies[3].velocity[1] = 35020.0; bodies[3].velocity[2] = 0.0;

    strcpy(bodies[4].name, "Jupiter");
    bodies[4].mass = 1.898e27;
    bodies[4].position[0] = 778500000000.0; bodies[4].position[1] = 0.0; bodies[4].position[2] = 0.0;
    bodies[4].velocity[0] = 0.0;   bodies[4].velocity[1] = 13100.0; bodies[4].velocity[2] = 0.0;
}

void calculate_gravitational_force(Body *bodies, double forces[NUM_BODIES][3]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        forces[i][0] = 0.0;
        forces[i][1] = 0.0;
        forces[i][2] = 0.0;
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double r[3];
                double distance;
                for (int k = 0; k < 3; k++) {
                    r[k] = bodies[j].position[k] - bodies[i].position[k];
                }
                distance = sqrt(r[0]*r[0] + r[1]*r[1] + r[2]*r[2]);
                double force_magnitude = G * bodies[i].mass * bodies[j].mass / (distance * distance);
                for (int k = 0; k < 3; k++) {
                    forces[i][k] += (force_magnitude * r[k]) / distance;  // Force vector components
                }
            }
        }
    }
}

void update_bodies(Body *bodies, double forces[NUM_BODIES][3]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < 3; j++) {
            double acceleration = forces[i][j] / bodies[i].mass;
            bodies[i].velocity[j] += acceleration * TIME_STEP;
            bodies[i].position[j] += bodies[i].velocity[j] * TIME_STEP;
        }
    }
}

void print_bodies(Body *bodies) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body: %s, Position: (%.2e, %.2e, %.2e), Velocity: (%.2e, %.2e, %.2e)\n",
               bodies[i].name, bodies[i].position[0], bodies[i].position[1], bodies[i].position[2],
               bodies[i].velocity[0], bodies[i].velocity[1], bodies[i].velocity[2]);
    }
    printf("\n");
}

int main() {
    Body bodies[NUM_BODIES];
    double forces[NUM_BODIES][3];  

    initialize_bodies(bodies);
    printf("Initial state:\n");
    print_bodies(bodies);

    int steps = SIMULATION_TIME / TIME_STEP;
    for (int i = 0; i < steps; i++) {
        calculate_gravitational_force(bodies, forces);
        update_bodies(bodies, forces);
        if (i % 60 == 0) { // Print every minute (60 seconds)
            printf("State at time %ds:\n", i * TIME_STEP);
            print_bodies(bodies);
        }
    }
    
    return 0;
}