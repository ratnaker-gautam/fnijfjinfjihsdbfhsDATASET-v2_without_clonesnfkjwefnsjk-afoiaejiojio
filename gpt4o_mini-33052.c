//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <stdbool.h>

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.01 // Simulation time step (s)
#define MAX_TIME 10.0 // Maximum time for simulation (s)
#define NUM_OBJECTS 2 // Number of objects in simulation

typedef struct {
    double mass; // Mass of the object (kg)
    double position[2]; // Position of the object (m)
    double velocity[2]; // Velocity of the object (m/s)
} Object;

void initialize_objects(Object objects[]) {
    // Initialize the first object (Ball)
    objects[0].mass = 1.0; // 1 kg
    objects[0].position[0] = 0.0; // Start at origin (x)
    objects[0].position[1] = 0.0; // Start at origin (y)
    objects[0].velocity[0] = 2.0; // 2 m/s in x direction
    objects[0].velocity[1] = 5.0; // 5 m/s in y direction

    // Initialize the second object (Block)
    objects[1].mass = 2.0; // 2 kg
    objects[1].position[0] = 0.0; // Start at origin (x)
    objects[1].position[1] = 10.0; // Start 10 m above the ground (y)
    objects[1].velocity[0] = 1.0; // 1 m/s in x direction
    objects[1].velocity[1] = 0.0; // No initial y velocity
}

void update_position(Object *obj) {
    obj->position[0] += obj->velocity[0] * TIME_STEP; // Update x position
    obj->position[1] += obj->velocity[1] * TIME_STEP; // Update y position
}

void apply_gravity(Object *obj) {
    obj->velocity[1] -= G * TIME_STEP; // Update y velocity with gravity
}

void print_simulation_state(Object objects[]) {
    printf("Time\tObject 1 (x, y)\tObject 2 (x, y)\n");
    printf("---------------------------------------------------------\n");
}

void print_positions(double time, Object objects[]) {
    printf("%.2f\t(%.2f, %.2f)\t(%.2f, %.2f)\n", time, 
           objects[0].position[0], objects[0].position[1], 
           objects[1].position[0], objects[1].position[1]);
}

bool check_for_ground_collision(Object *obj) {
    if (obj->position[1] <= 0) {
        obj->position[1] = 0; // Set position to ground level
        obj->velocity[1] = -obj->velocity[1]; // Reverse velocity (bouncing effect)
        return true; // Collision occurred
    }
    return false; // No collision
}

int main() {
    Object objects[NUM_OBJECTS];
    initialize_objects(objects);

    double time = 0.0;

    print_simulation_state(objects);

    while (time <= MAX_TIME) {
        usleep(100000); // Sleep for 100 ms for better visualization
        apply_gravity(&objects[0]);
        apply_gravity(&objects[1]);
        update_position(&objects[0]);
        update_position(&objects[1]);

        check_for_ground_collision(&objects[0]);
        check_for_ground_collision(&objects[1]);

        print_positions(time, objects);
        time += TIME_STEP;
    }

    return 0;
}