//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define DT 0.1 // Time step for the simulation (seconds)
#define SIM_DURATION 10 // Total duration of the simulation (seconds)

typedef struct {
    float x; // X position
    float y; // Y position
    float vx; // X velocity
    float vy; // Y velocity
    float radius; // Radius of the object
} Object;

void initializeObject(Object* obj, float x, float y, float vx, float vy, float radius) {
    obj->x = x;
    obj->y = y;
    obj->vx = vx;
    obj->vy = vy;
    obj->radius = radius;
}

void updateObject(Object* obj) {
    // Update velocity due to gravity
    obj->vy -= G * DT;

    // Update position based on velocity
    obj->x += obj->vx * DT;
    obj->y += obj->vy * DT;

    // Simple ground collision
    if (obj->y < obj->radius) {
        obj->y = obj->radius; // Reset position to ground level
        obj->vy = -obj->vy * 0.8; // Reverse velocity and apply damping factor
    }
}

void printState(const Object* obj, float time) {
    printf("Time: %.2f s - Position: (%.2f, %.2f) - Velocity: (%.2f, %.2f)\n", 
            time, obj->x, obj->y, obj->vx, obj->vy);
}

void simulate(Object* obj) {
    for (float t = 0; t <= SIM_DURATION; t += DT) {
        updateObject(obj);
        printState(obj, t);
        usleep(100000); // Sleep for a short time to simulate real time
    }
}

int main() {
    Object ball;
    initializeObject(&ball, 0.0, 10.0, 1.0, 0.0, 1.0); // Starting at (0, 10), with downwards velocity

    printf("Starting simulation...\n");
    simulate(&ball);

    return 0;
}