//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define DEG_TO_RAD (PI/180.0)

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    Vector position;
    Vector velocity;
    Vector acceleration;
} Object;

Object create_object(double mass, double x, double y, double z, double vx, double vy, double vz) {
    Object obj = {
       .position = {x, y, z},
       .velocity = {vx, vy, vz},
       .acceleration = {0, 0, 0}
    };
    obj.acceleration.x = 0 - (9.81 * mass);
    return obj;
}

void update_object(Object* obj, double dt) {
    obj->velocity.x += obj->acceleration.x * dt;
    obj->velocity.y += obj->acceleration.y * dt;
    obj->velocity.z += obj->acceleration.z * dt;

    obj->position.x += obj->velocity.x * dt;
    obj->position.y += obj->velocity.y * dt;
    obj->position.z += obj->velocity.z * dt;
}

void print_object(Object obj) {
    printf("%.2f %.2f %.2f %.2f %.2f %.2f\n",
           obj.position.x, obj.position.y, obj.position.z,
           obj.velocity.x, obj.velocity.y, obj.velocity.z);
}

int main() {
    Object ball = create_object(1.0, 0, 0, 0, 0, 0, 0);

    double dt = 0.01;
    int steps = 100;

    for (int i = 0; i < steps; i++) {
        update_object(&ball, dt);
        print_object(ball);
    }

    return 0;
}