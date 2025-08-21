//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_BODIES 3  // Number of celestial bodies

typedef struct {
    double mass;       // Mass of the body in kg
    double position[3]; // Position of the body (x, y, z) in meters
    double velocity[3]; // Velocity of the body (vx, vy, vz) in m/s
} Body;

void initialize_bodies(Body bodies[]);
void compute_gravitation(Body* body1, Body* body2, double* force);
void update_velocity(Body* body, double* force, double dt);
void update_position(Body* body, double dt);
void print_state(const Body bodies[]);

int main() {
    Body bodies[NUM_BODIES];
    initialize_bodies(bodies);
    
    double dt = 1.0; // Time step in seconds
    int steps = 1000; // Number of time steps

    for (int i = 0; i < steps; i++) {
        double forces[NUM_BODIES][3] = {0};

        // Compute gravitational forces
        for (int j = 0; j < NUM_BODIES; j++) {
            for (int k = j + 1; k < NUM_BODIES; k++) {
                double force[3] = {0};
                compute_gravitation(&bodies[j], &bodies[k], force);
                for (int l = 0; l < 3; l++) {
                    forces[j][l] += force[l];
                    forces[k][l] -= force[l]; // Action-reaction
                }
            }
        }

        // Update positions and velocities
        for (int j = 0; j < NUM_BODIES; j++) {
            update_velocity(&bodies[j], forces[j], dt);
            update_position(&bodies[j], dt);
        }

        // Print state
        printf("Step %d:\n", i+1);
        print_state(bodies);
    }

    return 0;
}

void initialize_bodies(Body bodies[]) {
    bodies[0].mass = 5.972e24; // Earth
    bodies[0].position[0] = 0.0; bodies[0].position[1] = 0.0; bodies[0].position[2] = 0.0; // Position at origin
    bodies[0].velocity[0] = 0.0; bodies[0].velocity[1] = 0.0; bodies[0].velocity[2] = 0.0; // Rest initially

    bodies[1].mass = 7.34767309e22; // Moon
    bodies[1].position[0] = 384400000.0; bodies[1].position[1] = 0.0; bodies[1].position[2] = 0.0; // Initial Moon position
    bodies[1].velocity[0] = 0.0; bodies[1].velocity[1] = 1022; bodies[1].velocity[2] = 0.0; // Initial orbital velocity

    bodies[2].mass = 1.989e30; // Sun
    bodies[2].position[0] = 0.0; bodies[2].position[1] = 0.0; bodies[2].position[2] = 1.496e11; // Initial Sun position
    bodies[2].velocity[0] = 0.0; bodies[2].velocity[1] = 0.0; bodies[2].velocity[2] = 0.0; // Rest initially
}

void compute_gravitation(Body* body1, Body* body2, double* force) {
    double r[3];
    for (int i = 0; i < 3; i++) {
        r[i] = body2->position[i] - body1->position[i];
    }
    
    double distance_squared = r[0]*r[0] + r[1]*r[1] + r[2]*r[2];
    double distance = sqrt(distance_squared);
    double strength = (G * body1->mass * body2->mass) / distance_squared;

    for (int i = 0; i < 3; i++) {
        force[i] = strength * (r[i] / distance); // Force vector
    }
}

void update_velocity(Body* body, double* force, double dt) {
    for (int i = 0; i < 3; i++) {
        body->velocity[i] += (force[i] / body->mass) * dt; // Update velocity
    }
}

void update_position(Body* body, double dt) {
    for (int i = 0; i < 3; i++) {
        body->position[i] += body->velocity[i] * dt; // Update position
    }
}

void print_state(const Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: Mass: %.2e kg, Position: (%.2f, %.2f, %.2f), Velocity: (%.2f, %.2f, %.2f)\n",
                i, bodies[i].mass, bodies[i].position[0], bodies[i].position[1], bodies[i].position[2], 
                bodies[i].velocity[0], bodies[i].velocity[1], bodies[i].velocity[2]);
    }
}