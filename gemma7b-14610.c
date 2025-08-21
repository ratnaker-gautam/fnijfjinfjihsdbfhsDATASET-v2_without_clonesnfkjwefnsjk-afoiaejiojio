//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY_CONSTANT 6.674e-11

typedef struct CelestialObject {
    double mass;
    double position_x;
    double position_y;
    double position_z;
    double velocity_x;
    double velocity_y;
    double velocity_z;
} CelestialObject;

void calculate_force(CelestialObject *object1, CelestialObject *object2) {
    double dx = object2->position_x - object1->position_x;
    double dy = object2->position_y - object1->position_y;
    double dz = object2->position_z - object1->position_z;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    double force = GRAVITY_CONSTANT * object2->mass * object1->mass / distance;

    object1->velocity_x += force * dx / object1->mass;
    object1->velocity_y += force * dy / object1->mass;
    object1->velocity_z += force * dz / object1->mass;
}

int main() {
    CelestialObject object1 = {
        .mass = 100,
        .position_x = 0,
        .position_y = 0,
        .position_z = 0,
        .velocity_x = 0,
        .velocity_y = 0,
        .velocity_z = 0
    };

    CelestialObject object2 = {
        .mass = 50,
        .position_x = 2,
        .position_y = 0,
        .position_z = 0,
        .velocity_x = 0,
        .velocity_y = 0,
        .velocity_z = 0
    };

    int time = 0;

    while (time < 100) {
        calculate_force(&object1, &object2);

        object1.position_x += object1.velocity_x * time;
        object1.position_y += object1.velocity_y * time;
        object1.position_z += object1.velocity_z * time;

        time++;
    }

    printf("Position of object 1 after 100 steps:");
    printf("\nX: %.2f", object1.position_x);
    printf("\nY: %.2f", object1.position_y);
    printf("\nZ: %.2f", object1.position_z);

    return 0;
}