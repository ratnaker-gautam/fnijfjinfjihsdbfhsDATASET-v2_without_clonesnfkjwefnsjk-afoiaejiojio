//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265359
#define G 9.81

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double mass;
    Vector position;
    Vector velocity;
    Vector acceleration;
} Object;

void init_object(Object *obj, double m, double x, double y, double z, double vx, double vy, double vz) {
    obj->mass = m;
    obj->position.x = x;
    obj->position.y = y;
    obj->position.z = z;
    obj->velocity.x = vx;
    obj->velocity.y = vy;
    obj->velocity.z = vz;
    obj->acceleration.x = 0;
    obj->acceleration.y = 0;
    obj->acceleration.z = 0;
}

void update_acceleration(Object *obj) {
    obj->acceleration.x = 0;
    obj->acceleration.y = 0;
    obj->acceleration.z = -G;
}

void update_velocity(Object *obj, double dt) {
    obj->velocity.x += obj->acceleration.x * dt;
    obj->velocity.y += obj->acceleration.y * dt;
    obj->velocity.z += obj->acceleration.z * dt;
}

void update_position(Object *obj, double dt) {
    obj->position.x += obj->velocity.x * dt;
    obj->position.y += obj->velocity.y * dt;
    obj->position.z += obj->velocity.z * dt;
}

void print_object(Object *obj) {
    printf("Mass: %f\n", obj->mass);
    printf("Position: (%f, %f, %f)\n", obj->position.x, obj->position.y, obj->position.z);
    printf("Velocity: (%f, %f, %f)\n", obj->velocity.x, obj->velocity.y, obj->velocity.z);
    printf("Acceleration: (%f, %f, %f)\n", obj->acceleration.x, obj->acceleration.y, obj->acceleration.z);
}

int main() {
    srand(time(NULL));

    Object obj1, obj2;
    init_object(&obj1, 10, 0, 0, 0, 0, 0, 0);
    init_object(&obj2, 20, 0, 10, 0, 0, 0, 0);

    double dt = 0.01;
    int steps = 100;

    for (int i = 0; i < steps; i++) {
        update_acceleration(&obj1);
        update_acceleration(&obj2);

        update_velocity(&obj1, dt);
        update_velocity(&obj2, dt);

        update_position(&obj1, dt);
        update_position(&obj2, dt);

        if (obj1.position.z < -10 || obj2.position.z < -10) {
            printf("Collision detected!\n");
            break;
        }
    }

    print_object(&obj1);
    print_object(&obj2);

    return 0;
}