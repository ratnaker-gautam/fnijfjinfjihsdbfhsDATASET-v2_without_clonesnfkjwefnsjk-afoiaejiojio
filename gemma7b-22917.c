//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: romantic
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialObject {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialObject;

void calculate_acceleration(CelestialObject *object, CelestialObject *other) {
    double dx = other->x - object->x;
    double dy = other->y - object->y;
    double dz = other->z - object->z;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    double acceleration = G * other->mass / distance * distance;

    object->vx += acceleration * dx / object->mass;
    object->vy += acceleration * dy / object->mass;
    object->vz += acceleration * dz / object->mass;
}

int main() {
    CelestialObject object1 = {
        .mass = 10,
        .x = 0,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    CelestialObject object2 = {
        .mass = 20,
        .x = 5,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    double time = 0;

    while (time < 10) {
        calculate_acceleration(&object1, &object2);
        calculate_acceleration(&object2, &object1);

        object1.x += object1.vx * time;
        object1.y += object1.vy * time;
        object1.z += object1.vz * time;

        object2.x += object2.vx * time;
        object2.y += object2.vy * time;
        object2.z += object2.vz * time;

        time++;
    }

    printf("The final positions of the objects:\n");
    printf("Object 1: (%f, %f, %f)\n", object1.x, object1.y, object1.z);
    printf("Object 2: (%f, %f, %f)\n", object2.x, object2.y, object2.z);

    return 0;
}