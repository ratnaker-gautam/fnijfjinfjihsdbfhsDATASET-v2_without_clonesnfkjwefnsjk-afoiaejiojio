//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

// Constants
#define GRAVITY 9.81        // m/s^2
#define TIME_STEP 0.01      // secs
#define NUM_OBJECTS 3       // Number of objects in simulation

typedef struct {
    double mass;           // kg
    double position[2];    // position[0]: x, position[1]: y
    double velocity[2];    // velocity[0]: vx, velocity[1]: vy
} Object;

void initialize_objects(Object* objects) {
    // Initialize a few objects with random positions and velocities
    for (int i = 0; i < NUM_OBJECTS; i++) {
        objects[i].mass = (rand() % 100 + 1) / 10.0; // mass between 0.1 kg to 10 kg
        objects[i].position[0] = (rand() % 200)/10.0 - 10.0; // x position range: -10 to 10 m
        objects[i].position[1] = (rand() % 200)/10.0; // y position range: 0 to 20 m
        objects[i].velocity[0] = (rand() % 200)/100.0 - 1.0; // vx range: -1 to 1 m/s
        objects[i].velocity[1] = (rand() % 200)/100.0; // vy range: 0 to 2 m/s
    }
}

void update_position(Object* obj) {
    // Update object's position based on velocity
    obj->position[0] += obj->velocity[0] * TIME_STEP;
    obj->position[1] += obj->velocity[1] * TIME_STEP;
}

void apply_gravity(Object* obj) {
    // Applying gravity to the object's velocity
    obj->velocity[1] -= GRAVITY * TIME_STEP; // Increment the negative y velocity
}

void check_ground_collision(Object* obj) {
    // Check for ground collision and respond
    if (obj->position[1] < 0) {
        obj->position[1] = 0; // Reset to ground level
        obj->velocity[1] = -obj->velocity[1] * 0.8; // Reflect velocity with some energy loss
    }
}

void print_state(Object* objects) {
    // Print the current state of each object
    for (int i = 0; i < NUM_OBJECTS; i++) {
        printf("Object %d: Position (%.2f, %.2f) | Velocity (%.2f, %.2f) | Mass (%.2f kg)\n",
               i, objects[i].position[0], objects[i].position[1],
               objects[i].velocity[0], objects[i].velocity[1], objects[i].mass);
    }
    printf("\n");
}

int main() {
    Object objects[NUM_OBJECTS];
    initialize_objects(objects);

    // Simulation loop
    for (int step = 0; step < 100; step++) {
        printf("=== Time: %.2f s ===\n", step * TIME_STEP);
        print_state(objects);

        for (int i = 0; i < NUM_OBJECTS; i++) {
            apply_gravity(&objects[i]);    // Apply gravity
            update_position(&objects[i]);   // Update position
            check_ground_collision(&objects[i]); // Handle collision with ground
        }

        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}