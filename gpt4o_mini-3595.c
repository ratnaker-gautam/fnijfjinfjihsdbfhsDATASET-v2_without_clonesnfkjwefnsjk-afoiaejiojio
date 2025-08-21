//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 9.81 // gravity constant
#define TIMESTEP 0.01 // time step for the simulation
#define MAX_BODIES 100 // max bodies in the simulation

typedef struct {
    double mass; // mass of the body
    double position[2]; // position in 2D space
    double velocity[2]; // velocity
} Body;

void calculate_gravity(Body *a, Body *b) {
    double dx = b->position[0] - a->position[0];
    double dy = b->position[1] - a->position[1];
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // avoid division by zero

    double force = (G * a->mass * b->mass) / (distance * distance);
    double ax = force * (dx / distance) / a->mass; // acceleration in x
    double ay = force * (dy / distance) / a->mass; // acceleration in y

    a->velocity[0] += ax * TIMESTEP; // update velocity
    a->velocity[1] += ay * TIMESTEP; // update velocity
}

void update_position(Body *body) {
    body->position[0] += body->velocity[0] * TIMESTEP; // update x position
    body->position[1] += body->velocity[1] * TIMESTEP; // update y position
}

void print_body_state(Body *body) {
    printf("Mass: %.2f | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n",
           body->mass, body->position[0], body->position[1], 
           body->velocity[0], body->velocity[1]);
}

int main() {
    srand(time(NULL)); // seed for random number generation
    Body bodies[MAX_BODIES];
    int num_bodies = 10; // let’s say 10 bodies for this simulation

    // Initialize bodies with random masses and positions
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].mass = rand() % 10 + 1; // mass between 1 and 10
        bodies[i].position[0] = (rand() % 200) - 100; // position between -100 and 100
        bodies[i].position[1] = (rand() % 200) - 100;
        bodies[i].velocity[0] = 0; // initial velocity
        bodies[i].velocity[1] = 0; // initial velocity
        print_body_state(&bodies[i]);
    }

    printf("\n--- Entering simulation loop ---\n");
    for (int step = 0; step < 500; step++) { // simulate for 500 steps
        for (int i = 0; i < num_bodies; i++) {
            for (int j = i + 1; j < num_bodies; j++) {
                calculate_gravity(&bodies[i], &bodies[j]);
            }
        }

        for (int i = 0; i < num_bodies; i++) {
            update_position(&bodies[i]);
            print_body_state(&bodies[i]); // print each body state
        }

        printf("\n--- End of step %d ---\n", step);
    }

    printf("\n--- Simulation ended ---\n");
    return 0;
}