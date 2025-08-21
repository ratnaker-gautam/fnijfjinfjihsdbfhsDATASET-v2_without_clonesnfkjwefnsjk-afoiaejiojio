//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_BODIES 5
#define G 6.67430e-11 // gravitational constant

typedef struct {
    double mass;
    double position[2];
    double velocity[2];
} Body;

void initialize_bodies(Body bodies[]) {
    bodies[0] = (Body){5.972e24, {0, 0}, {0, 0}}; // Earth
    bodies[1] = (Body){7.348e22, {384400000, 0}, {0, 1022}}; // Moon
    bodies[2] = (Body){1.989e30, {1.496e11, 0}, {0, 29780}}; // Sun
    bodies[3] = (Body){6.4171e23, {2.279e11, 0}, {0, 24077}}; // Mars
    bodies[4] = (Body){3.3011e23, {5.791e10, 0}, {0, 47400}}; // Mercury
}

void calculate_gravitational_force(Body* a, Body* b, double* fx, double* fy) {
    double dx = b->position[0] - a->position[0];
    double dy = b->position[1] - a->position[1];
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return; // Avoid division by zero
    double force = (G * a->mass * b->mass) / (distance * distance);
    *fx += force * (dx / distance);
    *fy += force * (dy / distance);
}

void update_bodies(Body bodies[], double dt) {
    double fx[NUM_BODIES] = {0};
    double fy[NUM_BODIES] = {0};

    // Calculate forces on each body
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double fx_ij = 0, fy_ij = 0;
                calculate_gravitational_force(&bodies[i], &bodies[j], &fx_ij, &fy_ij);
                fx[i] += fx_ij;
                fy[i] += fy_ij;
            }
        }
    }

    // Update velocity and position of each body
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].velocity[0] += (fx[i] / bodies[i].mass) * dt;
        bodies[i].velocity[1] += (fy[i] / bodies[i].mass) * dt;
        bodies[i].position[0] += bodies[i].velocity[0] * dt;
        bodies[i].position[1] += bodies[i].velocity[1] * dt;
    }
}

void print_bodies(const Body bodies[]) {
    printf("Body states:\n");
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: Mass = %.2e kg, Position = (%.2e, %.2e), Velocity = (%.2e, %.2e)\n", 
               i, bodies[i].mass, bodies[i].position[0], bodies[i].position[1], 
               bodies[i].velocity[0], bodies[i].velocity[1]);
    }
    printf("\n");
}

int main() {
    Body bodies[NUM_BODIES];
    initialize_bodies(bodies);
    
    double dt = 10000; // time step in seconds
    int steps = 1000; // number of steps to simulate
    printf("Starting simulation...\n");
    
    for (int i = 0; i < steps; i++) {
        update_bodies(bodies, dt);
        print_bodies(bodies);
        usleep(100000); // slow down output for better visualization
    }
    
    printf("Simulation finished.\n");
    return 0;
}