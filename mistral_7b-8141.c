//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI M_PI

// Mass on spring system
typedef struct {
    double mass;
    double position;
    double velocity;
    double spring_constant;
    double damping_coefficient;
    double length_at_rest;
} SpringMass;

// Function to update the state of the mass on spring system
void update(SpringMass* mass, double dt) {
    double force = mass->spring_constant * (mass->length_at_rest - mass->position);
    mass->velocity += force / mass->mass * dt;
    mass->position += mass->velocity * dt;

    // Damping force
    if (mass->damping_coefficient > 0) {
        mass->velocity -= mass->damping_coefficient * mass->velocity * dt;
    }
}

int main() {
    int num_steps = 1000;
    double dt = 0.001; // Time step size
    double initial_displacement = 0.05; // Initial displacement

    // Initialize mass on spring system
    SpringMass mass = {
        0.01, // Mass
        initial_displacement, // Position
        0, // Velocity
        1000, // Spring constant
        0.1, // Damping coefficient
        0 // Length at rest
    };

    // Run simulation
    for (int i = 0; i < num_steps; i++) {
        update(&mass, dt);
        printf("Step %d: Position = %.6f, Velocity = %.6f\n", i, mass.position, mass.velocity);
    }

    return 0;
}