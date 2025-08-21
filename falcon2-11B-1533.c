//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <math.h>

#define M_PI 3.14159265358979323846

typedef struct {
    float x;
    float y;
    float z;
} Vector3D;

typedef struct {
    Vector3D position;
    Vector3D velocity;
    Vector3D acceleration;
} Body;

void update(Body* body) {
    body->velocity.x += body->acceleration.x;
    body->velocity.y += body->acceleration.y;
    body->velocity.z += body->acceleration.z;
    body->position.x += body->velocity.x;
    body->position.y += body->velocity.y;
    body->position.z += body->velocity.z;
}

void draw(Body* body) {
    printf("x: %.3f, y: %.3f, z: %.3f\n", body->position.x, body->position.y, body->position.z);
}

int main() {
    Body earth;
    earth.position.x = 0;
    earth.position.y = 0;
    earth.position.z = 0;
    earth.velocity.x = 0;
    earth.velocity.y = 0;
    earth.velocity.z = 0;
    earth.acceleration.x = 0;
    earth.acceleration.y = 0;
    earth.acceleration.z = 0;

    Body moon;
    moon.position.x = 0;
    moon.position.y = 0;
    moon.position.z = 0;
    moon.velocity.x = 0;
    moon.velocity.y = 0;
    moon.velocity.z = 0;
    moon.acceleration.x = 0;
    moon.acceleration.y = 0;
    moon.acceleration.z = 0;

    while (1) {
        update(&earth);
        update(&moon);
        draw(&earth);
        draw(&moon);
    }
    return 0;
}