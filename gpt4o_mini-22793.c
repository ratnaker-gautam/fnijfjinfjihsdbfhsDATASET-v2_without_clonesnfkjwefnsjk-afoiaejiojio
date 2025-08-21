//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define G 9.81 // Gravity constant for earth
#define DT 0.01 // Time step for simulation
#define MAX_STEPS 1000 // Maximum steps in the simulation

typedef struct {
    double position; // Position of the object
    double velocity; // Velocity of the object
    double mass; // Mass of the object
} Object;

void initializeObject(Object *obj, double initialPosition, double initialVelocity, double mass) {
    obj->position = initialPosition;
    obj->velocity = initialVelocity;
    obj->mass = mass;
}

void updateObject(Object *obj) {
    // Update velocity using the acceleration due to gravity
    double acceleration = -G; // negative because gravity acts downward
    obj->velocity += acceleration * DT;

    // Update position using the velocity
    obj->position += obj->velocity * DT;
}

void printState(int step, Object *obj) {
    printf("Step: %d | Position: %.2f m | Velocity: %.2f m/s\n", step, obj->position, obj->velocity);
}

int main() {
    Object ball;
    
    double initialPosition = 100.0; // Initial height in meters
    double initialVelocity = 0.0; // Initial velocity in m/s
    double mass = 1.0; // Mass of the ball in kg

    initializeObject(&ball, initialPosition, initialVelocity, mass);

    printf("Starting Simulation of Free Fall\n");
    printf("Initial Position: %.2f m | Initial Velocity: %.2f m/s | Mass: %.2f kg\n",
           ball.position, ball.velocity, ball.mass);
    printf("====================================\n");

    for (int step = 0; step < MAX_STEPS; step++) {
        printState(step, &ball);
        updateObject(&ball);
        
        if (ball.position <= 0) {
            printf("The object has hit the ground at step %d\n", step);
            break;
        }

        usleep(100000); // Sleep for 100 ms to simulate real time delay
    }

    printf("Simulation Complete\n");

    return 0;
}